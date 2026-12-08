#include "FileManager.h"

#include <iostream>
#include <vector>
#include <limits>
#include <memory>
#include <sstream>
#include <string>

namespace {

bool readText(const char* prompt, std::string& value)
{
    while (true)
    {
        std::cout << prompt;
        if (!std::getline(std::cin, value))
            return false;
        const auto first = value.find_first_not_of(" \t\r");
        if (first != std::string::npos)
        {
            value.erase(value.find_last_not_of(" \t\r") + 1);
            value.erase(0, first);
            return true;
        }
        std::cout << "Enter a value.\n";
    }
}

template <typename Number>
bool readNumber(const char* prompt, Number minimum, Number maximum, Number& value)
{
    std::string line;
    while (true)
    {
        std::cout << prompt;
        if (!std::getline(std::cin, line))
            return false;
        std::istringstream input(line);
        if (input >> value && (input >> std::ws).eof() && value >= minimum && value <= maximum)
            return true;
        std::cout << "Invalid number. Try again.\n";
    }
}

bool readDeadline(Dates& deadline)
{
    int day, month, year;
    while (readNumber("Due day: ", 1, 31, day) &&
           readNumber("Due month: ", 1, 12, month) &&
           readNumber("Due year: ", 1, 9999, year))
    {
        if (deadline.set_due_date(day, month, year))
            return true;
    }
    return false;
}

bool addModule(student& profile)
{
    std::string code, title;
    int credits;
    if (!readText("Module code: ", code) ||
        !readText("Module title: ", title) ||
        !readNumber("Credits: ", 1, std::numeric_limits<int>::max(), credits))
        return false;

    auto module = std::make_unique<Module>(code, title, credits);
    if (!profile.add_module(module.get()))
        return false;
    module.release();
    std::cout << "Module added.\n";
    return true;
}

Module* chooseModule(student& profile)
{
    if (profile.get_moduleCount() == 0)
    {
        std::cout << "No modules. Add a module first.\n";
        return nullptr;
    }

    for (std::size_t i = 0; i < profile.get_moduleCount(); ++i)
    {
        Module& module = *profile.module_at(i);
        std::cout << i + 1 << ". " << module.get_code() << " - " << module.get_title() << '\n';
    }

    std::size_t choice;
    if (!readNumber("Module (0 to go back): ", std::size_t{0}, profile.get_moduleCount(), choice) ||
        choice == 0)
        return nullptr;
    return profile.module_at(choice - 1);
}

bool addAssessment(Module& module)
{
    std::string name;
    int type;
    double weight, hours;
    Dates deadline;
    if (!readText("Assessment name: ", name) ||
        !readNumber("Type (1 Class assessment, 2 Project, 3 Exam, 4 Homework, "
                    "5 Presentation, 6 Other): ", 1, 6, type) ||
        !readNumber("Weight (%): ", 0.0, 100.0, weight))
        return false;

    double totalWeight = weight;
    for (std::size_t i = 0; i < module.get_count(); ++i)
        totalWeight += module.assessment_at(i)->get_weight();
    if (totalWeight > 100.0 + 1e-9)
    {
        std::cout << "Assessment weights cannot total more than 100%.\n";
        return false;
    }

    if (!readDeadline(deadline) ||
        !readNumber("Estimated hours: ", 0.0, std::numeric_limits<double>::max(), hours))
        return false;

    auto assessment = std::make_unique<Assessment>(name, static_cast<AssessmentType>(type - 1),
                                                   "", weight, deadline, hours);
    std::string error;
    if (module.add_assessment(assessment.get(), error))
    {
        assessment.release();
        std::cout << "Assessment added.\n";
        return true;
    }
    std::cout << error << '\n';
    return false;
}

std::vector<DeadlineItem> sortedDeadlines(student& profile)
{
    std::vector<DeadlineItem> items;
    for (std::size_t moduleIndex = 0; moduleIndex < profile.get_moduleCount(); ++moduleIndex)
    {
        Module* module = profile.module_at(moduleIndex);
        for (std::size_t assessmentIndex = 0; assessmentIndex < module->get_count(); ++assessmentIndex)
        {
            const Assessment* assessment = module->assessment_at(assessmentIndex);
            if (!assessment->get_submitted())
                items.push_back({module, assessment});
        }
    }

    auto comesBefore = [](const DeadlineItem& a, const DeadlineItem& b)
    {
        const Dates& dateA = a.assessment->get_deadline();
        const Dates& dateB = b.assessment->get_deadline();
        if (dateA.getDue_Year() != dateB.getDue_Year())
            return dateA.getDue_Year() < dateB.getDue_Year();
        if (dateA.getDue_Month() != dateB.getDue_Month())
            return dateA.getDue_Month() < dateB.getDue_Month();
        if (dateA.getDue_Day() != dateB.getDue_Day())
            return dateA.getDue_Day() < dateB.getDue_Day();
        if (a.module->get_code() != b.module->get_code())
            return a.module->get_code() < b.module->get_code();
        return a.assessment->get_name() < b.assessment->get_name();
    };

    for (std::size_t i = 1; i < items.size(); ++i)
    {
        DeadlineItem item = items[i];
        std::size_t position = i;
        while (position > 0 && comesBefore(item, items[position - 1]))
        {
            items[position] = items[position - 1];
            --position;
        }
        items[position] = item;
    }
    return items;
}

void showDeadlines(student& profile)
{
    const auto items = sortedDeadlines(profile);

    if (items.empty())
    {
        std::cout << "No unsubmitted assessments.\n";
        return;
    }

    std::cout << "Open assessments by deadline (soonest first):\n";
    for (const DeadlineItem& item : items)
    {
        const Dates& date = item.assessment->get_deadline();
        std::cout << item.module->get_code() << " - " << item.assessment->get_name()
                  << " | due " << date.getDue_Day() << '/' << date.getDue_Month()
                  << '/' << date.getDue_Year() << '\n';
    }
}


void showModule(Module& module)
{
    std::cout << module.get_code() << " - " << module.get_title() << '\n';
    const auto grade = module.current_grade();
    if (grade)
        std::cout << "Current grade: " << *grade << "%\n";
    else
        std::cout << "No grades recorded.\n";

    if (module.get_count() == 0)
        std::cout << "No assessments.\n";

    for (std::size_t i = 0; i < module.get_count(); ++i)
    {
        const Assessment& assessment = *module.assessment_at(i);
        const Dates& due = assessment.get_deadline();
        std::cout << i + 1 << ". " << assessment.get_name()
                  << " | due " << due.getDue_Day() << '/' << due.getDue_Month() << '/' << due.getDue_Year()
                  << " | " << assessment.remaining_hours() << " h left";
        if (assessment.get_submitted())
            std::cout << " | submitted";
        const auto mark = assessment.getMark();
        if (mark)
            std::cout << " | mark " << *mark << '%';
        std::cout << '\n';
    }
}

bool updateAssessment(Module& module, int action)
{
    showModule(module);
    if (module.get_count() == 0)
        return false;

    std::size_t choice;
    if (!readNumber("Assessment (0 to go back): ", std::size_t{0}, module.get_count(), choice) ||
        choice == 0)
        return false;

    const std::size_t index = choice - 1;
    double value;
    if (action == 4 && readNumber("Hours to log: ", 0.0, std::numeric_limits<double>::max(), value))
    {
        if (!module.log_hours(index, value))
        {
            std::cout << "Cannot log those hours.\n";
            return false;
        }
        std::cout << "Hours logged.\n";
        return true;
    }
    if (action == 5 && module.submit_assessment(index))
    {
        std::cout << "Assessment submitted.\n";
        return true;
    }
    if (action == 6 && readNumber("Mark (%): ", 0.0, 100.0, value) &&
        module.record_mark(index, value))
    {
        std::cout << "Mark recorded.\n";
        return true;
    }
    return false;
}

std::unique_ptr<student> chooseProfile(const FileManager& files)
{
    while (std::cin)
    {
        std::cout << "\n1 Create profile\n2 Load profile\n0 Exit\n";
        int choice;
        if (!readNumber("Choice: ", 0, 2, choice) || choice == 0)
            break;

        std::string error, id;
        if (choice == 2)
        {
            const auto profiles = files.findProfiles(error);
            if (!error.empty())
                std::cout << error << '\n';
            else if (profiles.empty())
                std::cout << "No saved profiles.\n";
            if (profiles.empty())
                continue;
            for (const auto& savedId : profiles)
                std::cout << savedId << '\n';
        }
        if (!readText("Student ID: ", id))
            break;
        for (char& letter : id)
            if (letter >= 'a' && letter <= 'z')
                letter = static_cast<char>(letter - 'a' + 'A');
        if (choice == 2)
        {
            auto profile = files.loadProfile(id, error);
            if (profile)
                return profile;
        }
        else
        {
            std::string name, course;
            float hours;
            if (!readText("Name: ", name) || !readText("Course: ", course) ||
                !readNumber("Hours available per day: ", 0.0f, 24.0f, hours))
                break;
            auto profile = std::make_unique<student>(id, name, course, hours);
            if (files.createProfile(*profile, error))
                return profile;
        }
        std::cout << error << '\n';
    }
    return nullptr;
}

}

int main()
{
    FileManager files;
    std::cout << "Student Planner\n";
    auto active = chooseProfile(files);
    if (!active)
        return 0;
    student& profile = *active;
    std::cout << "Active profile: " << profile.get_studentID() << '\n';
    bool dirty = false;
    while (std::cin)
    {
        std::cout << "\n1 Add module\n2 View module and grades\n3 Add assessment\n"
                     "4 Log hours\n5 Submit assessment\n6 Record mark\n7 List deadlines\n"
                     "8 Save\n9 Export grades\n10 Export schedule\n0 Save and exit\n";
        int choice;
        if (!readNumber("Choice: ", 0, 10, choice))
            break;
        bool changed = false;
        std::string error, path;
        if (choice == 0 || choice == 8)
        {
            if (!files.saveProfile(profile, error))
                std::cout << error << '\n';
            else
            {
                dirty = false;
                std::cout << "Profile saved.\n";
                if (choice == 0)
                    return 0;
            }
        }
        else if (choice == 1)
            changed = addModule(profile);
        else if (choice == 7)
            showDeadlines(profile);
        else if (choice == 9 || choice == 10)
        {
            bool exported = choice == 9 ? files.exportGrades(profile, path, error)
                : files.exportSchedule(profile, sortedDeadlines(profile), path, error);
            std::cout << (exported ? "Exported to " + path : error) << '\n';
        }
        else if (Module* module = chooseModule(profile))
        {
            if (choice == 2)
                showModule(*module);
            else if (choice == 3)
                changed = addAssessment(*module);
            else
                changed = updateAssessment(*module, choice);
        }
        dirty = dirty || changed;
    }
    if (dirty)
        std::cerr << "Input ended with unsaved changes.\n";
    return dirty ? 1 : 0;
}