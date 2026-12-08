#include "FileManager.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <initializer_list>
#include <limits>
#include <sstream>

namespace
{
namespace fs = std::filesystem;

void writeRow(std::ostream& out, std::initializer_list<std::string> fields)
{
    bool first = true;
    for (const auto& field : fields)
    {
        if (!first)
            out << ',';
        first = false;
        if (field.find_first_of(",\"") == std::string::npos)
            out << field;
        else
        {
            out << '"';
            for (char c : field)
            {
                if (c == '"')
                    out << '"';
                out << c;
            }
            out << '"';
        }
    }
    out << '\n';
}

bool readRow(const std::string& line, std::vector<std::string>& fields)
{
    fields.clear();
    std::size_t i = 0;
    do
    {
        auto& field = fields.emplace_back();
        if (i < line.size() && line[i] == '"')
        {
            ++i;
            while (true)
            {
                if (i == line.size())
                    return false;
                char c = line[i++];
                if (c == '"')
                {
                    if (i == line.size() || line[i] != '"')
                        break;
                    ++i;
                }
                field += c;
            }
        }
        else
            while (i < line.size() && line[i] != ',' && line[i] != '"')
                field += line[i++];
        if (i == line.size())
            return true;
    } while (line[i++] == ',');
    return false;
}

template <typename Number>
bool readNumber(const std::string& text, Number& value, Number min, Number max)
{
    std::istringstream input(text);
    return (input >> value) && (input >> std::ws).eof() && value >= min && value <= max;
}

std::string numberText(double value)
{
    std::ostringstream text;
    text << std::setprecision(17) << value;
    return text.str();
}

// Finish writing a temporary file before replacing the previous save.
template <typename WriteRows>
bool writeFile(const fs::path& path, WriteRows writeRows, std::string& error)
{
    std::error_code ec;
    fs::create_directories(path.parent_path(), ec);
    const fs::path temporary = path.string() + ".tmp";
    if (ec || !fs::create_directory(temporary, ec))
    {
        error = "Could not prepare to write " + path.string();
        return false;
    }
    const fs::path draft = temporary / "rows.csv";
    std::ofstream out(draft);
    if (out)
        writeRows(out);
    out.close();
    bool saved = !out.fail();
    if (saved)
    {
        fs::rename(draft, path, ec);
        saved = !ec;
    }
    fs::remove(draft, ec);
    fs::remove(temporary, ec);
    error = saved ? "" : "Could not write " + path.string();
    return saved;
}
}

FileManager::FileManager(std::filesystem::path rootPath) : root(rootPath) {}

bool FileManager::validId(const std::string& id) const
{
    return !id.empty() && id.size() <= 32 &&
        id.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_") == std::string::npos;
}

std::vector<std::string> FileManager::findProfiles(std::string& error) const
{
    error.clear();
    std::vector<std::string> ids;
    const auto directory = root / "data" / "students";
    try
    {
        if (fs::exists(directory))
            for (const auto& entry : fs::directory_iterator(directory))
                if (entry.is_regular_file() && entry.path().extension() == ".csv")
                {
                    const auto id = entry.path().stem().string();
                    if (validId(id))
                        ids.push_back(id);
                }
    }
    catch (const fs::filesystem_error& failure)
    {
        error = failure.what();
        return {};
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

bool FileManager::createProfile(student& profile, std::string& error) const
{
    if (!validId(profile.get_studentID()))
    {
        error = "Use 1–32 letters, numbers, hyphens or underscores for the student ID";
        return false;
    }
    try
    {
        if (fs::exists(fs::symlink_status(root / "data" / "students" /
                                         (profile.get_studentID() + ".csv"))))
        {
            error = "That profile already exists";
            return false;
        }
    }
    catch (const fs::filesystem_error& failure)
    {
        error = failure.what();
        return false;
    }
    return saveProfile(profile, error);
}

bool FileManager::saveProfile(student& profile, std::string& error) const
{
    const auto id = profile.get_studentID();
    if (!validId(id))
    {
        error = "Invalid profile ID";
        return false;
    }
    return writeFile(root / "data" / "students" / (id + ".csv"), [&](std::ostream& out) {
        writeRow(out, {"S", id, profile.get_name(), profile.get_course(),
                       numberText(profile.get_hours_Available_per_day())});
        for (std::size_t i = 0; i < profile.get_moduleCount(); ++i)
        {
            const Module& module = *profile.module_at(i);
            writeRow(out, {"M", module.get_code(), module.get_title(), std::to_string(module.get_credits())});
            for (std::size_t j = 0; j < module.get_count(); ++j)
            {
                const Assessment& a = *module.assessment_at(j);
                const Dates& due = a.get_deadline();
                const auto mark = a.getMark();
                writeRow(out, {"A", module.get_code(), a.get_name(), std::to_string(a.get_type()),
                    a.get_description(), numberText(a.get_weight()), std::to_string(due.getDue_Day()),
                    std::to_string(due.getDue_Month()), std::to_string(due.getDue_Year()),
                    numberText(a.get_estimated_hours()), numberText(a.get_hour_done()),
                    a.get_submitted() ? "1" : "0", mark ? numberText(*mark) : ""});
            }
        }
    }, error);
}

std::unique_ptr<student> FileManager::loadProfile(const std::string& id, std::string& error) const
{
    if (!validId(id))
    {
        error = "Invalid profile ID";
        return nullptr;
    }
    std::ifstream input(root / "data" / "students" / (id + ".csv"));
    if (!input)
    {
        error = "Could not open profile " + id;
        return nullptr;
    }
    std::vector<std::string> fields;
    std::string line;
    auto nextRow = [&] {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        return readRow(line, fields);
    };
    error = "Invalid student row at line 1";
    float hours;
    if (!std::getline(input, line) || !nextRow() || fields.size() != 5 ||
        fields[0] != "S" || fields[1] != id || fields[2].empty() || fields[3].empty() ||
        !readNumber(fields[4], hours, 0.0f, 24.0f))
        return nullptr;

    auto profile = std::make_unique<student>(id, fields[2], fields[3], hours);
    Module* module = nullptr;
    double totalWeight = 0.0;
    int lineNumber = 1;
    while (std::getline(input, line))
    {
        error = "Invalid profile row at line " + std::to_string(++lineNumber);
        if (!nextRow())
            return nullptr;
        if (fields[0] == "M" && fields.size() == 4)
        {
            int credits;
            if (fields[1].empty() || fields[2].empty() ||
                !readNumber(fields[3], credits, 1, std::numeric_limits<int>::max()))
                return nullptr;
            auto added = std::make_unique<Module>(fields[1], fields[2], credits);
            if (!profile->add_module(added.get()))
                return nullptr;
            module = added.release();
            totalWeight = 0.0;
            continue;
        }
        if (fields[0] != "A" || fields.size() != 13 || !module ||
            fields[1] != module->get_code() || fields[2].empty())
            return nullptr;

        int type, day, month, year;
        double weight, estimate, logged, mark;
        const double maxHours = std::numeric_limits<double>::max();
        const bool hasMark = !fields[12].empty();
        if (!readNumber(fields[3], type, 0, static_cast<int>(Other)) ||
            !readNumber(fields[5], weight, 0.0, 100.0) ||
            !readNumber(fields[6], day, 1, 31) || !readNumber(fields[7], month, 1, 12) ||
            !readNumber(fields[8], year, 1, 9999) || !readNumber(fields[9], estimate, 0.0, maxHours) ||
            !readNumber(fields[10], logged, 0.0, maxHours) ||
            (fields[11] != "0" && fields[11] != "1") ||
            (hasMark && !readNumber(fields[12], mark, 0.0, 100.0)))
            return nullptr;
        totalWeight += weight;
        Dates due;
        if (totalWeight > 100.0 + 1e-9 || !due.set_due_date(day, month, year))
            return nullptr;
        auto assessment = std::make_unique<Assessment>(fields[2], static_cast<AssessmentType>(type),
                                                       fields[4], weight, due, estimate);
        assessment->log_hours(logged);
        if (hasMark)
            assessment->set_mark(mark);
        if (fields[11] == "1")
            assessment->submit();
        std::string addError;
        if (!module->add_assessment(assessment.get(), addError))
            return nullptr;
        assessment.release();
    }
    if (!input.eof() || input.bad())
    {
        error = "Could not finish reading profile " + id;
        return nullptr;
    }
    error.clear();
    return profile;
}

bool FileManager::exportGrades(student& profile, std::string& path, std::string& error) const
{
    if (!validId(profile.get_studentID()))
    {
        error = "Invalid profile ID";
        return false;
    }
    path = (root / "exports" / (profile.get_studentID() + "-grades.csv")).string();
    return writeFile(path, [&](std::ostream& out) {
        writeRow(out, {"module_code", "title", "credits", "earned_points", "graded_weight", "current_grade"});
        for (std::size_t i = 0; i < profile.get_moduleCount(); ++i)
        {
            const Module& m = *profile.module_at(i);
            const auto grade = m.current_grade();
            writeRow(out, {m.get_code(), m.get_title(), std::to_string(m.get_credits()),
                           numberText(m.earned_points()), numberText(m.graded_weight()),
                           grade ? numberText(*grade) : ""});
        }
    }, error);
}

bool FileManager::exportSchedule(const student& profile, const std::vector<DeadlineItem>& items,
                                 std::string& path, std::string& error) const
{
    if (!validId(profile.get_studentID()))
    {
        error = "Invalid profile ID";
        return false;
    }
    path = (root / "exports" / (profile.get_studentID() + "-schedule.csv")).string();
    return writeFile(path, [&](std::ostream& out) {
        writeRow(out, {"module_code", "assessment", "due_day", "due_month", "due_year",
                       "estimated_hours", "hours_done", "remaining_hours"});
        for (const auto& item : items)
        {
            const Assessment& a = *item.assessment;
            const Dates& due = a.get_deadline();
            writeRow(out, {item.module->get_code(), a.get_name(), std::to_string(due.getDue_Day()),
                std::to_string(due.getDue_Month()), std::to_string(due.getDue_Year()),
                numberText(a.get_estimated_hours()), numberText(a.get_hour_done()),
                numberText(a.remaining_hours())});
        }
    }, error);
}
