#include "StudyPlanner.h"

void StudyPlanner::grow()
{
}

StudyPlanner::StudyPlanner()
{
}

StudyPlanner::~StudyPlanner()
{
}

bool StudyPlanner::add_Module(Module *)
{
    return false;
}

bool StudyPlanner::Remove_Module(string Code)
{
    return false;
}

Module *StudyPlanner::find_Module(string Code)
{
    return nullptr;
}

bool StudyPlanner::is_Overloaded()
{
    return false;
}

Assessment *StudyPlanner::recommended_next()
{
    return nullptr;
}

void StudyPlanner::print_schedule()
{
}

void StudyPlanner::print_grade_report()
{
}

bool StudyPlanner::load_from_file(string filename)
{
    return false;
}

bool StudyPlanner::save_to_file(string filename)
{
    return false;
}

double StudyPlanner::get_totalworkload()
{
    return 0.0;
}

double StudyPlanner::get_over_all_Average()
{
    return 0.0;
}
