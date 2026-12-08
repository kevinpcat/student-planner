#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Student.h"
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

struct DeadlineItem
{
    const Module* module;
    const Assessment* assessment;
};

class FileManager
{
private:
    std::filesystem::path root;
    bool validId(const std::string& id) const;

public:
    explicit FileManager(std::filesystem::path root = ".");

    std::vector<std::string> findProfiles(std::string& error) const;
    bool createProfile(student& profile, std::string& error) const;
    bool saveProfile(student& profile, std::string& error) const;
    std::unique_ptr<student> loadProfile(const std::string& id, std::string& error) const;
    bool exportGrades(student& profile, std::string& path, std::string& error) const;
    bool exportSchedule(const student& profile, const std::vector<DeadlineItem>& items,
                        std::string& path, std::string& error) const;
};

#endif