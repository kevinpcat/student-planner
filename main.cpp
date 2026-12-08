#include "Student.h"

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

void addModule(student& profile)
{
    std::string code, title;
    int credits;
    if (!readText("Module code: ", code) ||
        !readText("Module title: ", title) ||
        !readNumber("Credits: ", 1, std::numeric_limits<int>::max(), credits))
        return;

    auto module = std::make_unique<Module>(code, title, credits);
    if (profile.add_module(module.get()))
    {
        module.release();
        std::cout << "Module added.\n";
    }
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

void addAssessment(Module& module)
{
    std::string name;
    int type;
    double weight, hours;
    Dates deadline;
    if (!readText("Assessment name: ", name) ||
        !readNumber("Type (1 Class assessment, 2 Project, 3 Exam, 4 Homework, "
                    "5 Presentation, 6 Other): ", 1, 6, type) ||
        !readNumber("Weight (%): ", 0.0, 100.0, weight))
        return;

    double totalWeight = weight;
    for (std::size_t i = 0; i < module.get_count(); ++i)
        totalWeight += module.assessment_at(i)->get_weight();
    if (totalWeight > 100.0 + 1e-9)
    {
        std::cout << "Assessment weights cannot total more than 100%.\n";
        return;
    }

    if (!readDeadline(deadline) ||
        !readNumber("Estimated hours: ", 0.0, std::numeric_limits<double>::max(), hours))
        return;

    auto assessment = std::make_unique<Assessment>(name, static_cast<AssessmentType>(type - 1),
                                                   "", weight, deadline, hours);
    std::string error;
    if (module.add_assessment(assessment.get(), error))
    {
        assessment.release();
        std::cout << "Assessment added.\n";
    }
    else
    {
        std::cout << error << '\n';
    }
}

void showDeadlines(student& profile)
{
    struct DeadlineItem
    {
        std::string moduleCode;
        const Assessment* assessment;
    };

    std::vector<DeadlineItem> items;
    for (std::size_t moduleIndex = 0; moduleIndex < profile.get_moduleCount(); ++moduleIndex)
    {
        Module* module = profile.module_at(moduleIndex);
        for (std::size_t assessmentIndex = 0; assessmentIndex < module->get_count(); ++assessmentIndex)
        {
            const Assessment* assessment = module->assessment_at(assessmentIndex);
            if (!assessment->get_submitted())
                items.push_back({module->get_code(), assessment});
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
        if (a.moduleCode != b.moduleCode)
            return a.moduleCode < b.moduleCode;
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

    if (items.empty())
    {
        std::cout << "No unsubmitted assessments.\n";
        return;
    }

    std::cout << "Open assessments by deadline (soonest first):\n";
    for (const DeadlineItem& item : items)
    {
        const Dates& date = item.assessment->get_deadline();
        std::cout << item.moduleCode << " - " << item.assessment->get_name()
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

void updateAssessment(Module& module, int action)
{
    showModule(module);
    if (module.get_count() == 0)
        return;

    std::size_t choice;
    if (!readNumber("Assessment (0 to go back): ", std::size_t{0}, module.get_count(), choice) ||
        choice == 0)
        return;

    const std::size_t index = choice - 1;
    double value;
    if (action == 4 && readNumber("Hours to log: ", 0.0, std::numeric_limits<double>::max(), value))
    {
        if (module.log_hours(index, value))
            std::cout << "Hours logged.\n";
        else
            std::cout << "Cannot log hours on a submitted assessment.\n";
    }
    else if (action == 5 && module.submit_assessment(index))
        std::cout << "Assessment submitted.\n";
    else if (action == 6 && readNumber("Mark (%): ", 0.0, 100.0, value) &&
             module.record_mark(index, value))
        std::cout << "Mark recorded.\n";
}

}

int main()
{
    student profile;
    std::cout << "Student Planner\nChanges are not saved when you exit.\n";
    while (std::cin)
    {
        std::cout << "\n1 Add module\n2 View module and grades\n3 Add assessment\n"
                     "4 Log hours\n5 Submit assessment\n6 Record mark\n7 List deadlines\n0 Exit\n";
        int choice;
        if (!readNumber("Choice: ", 0, 7, choice) || choice == 0)
            break;
        if (choice == 1)
            addModule(profile);
        else if (choice == 7)
            showDeadlines(profile);
        else if (Module* module = chooseModule(profile))
        {
            if (choice == 2)
                showModule(*module);
            else if (choice == 3)
                addAssessment(*module);
            else
                updateAssessment(*module, choice);
        }
    }
    return 0;
}