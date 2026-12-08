#include "pch.h"
#include "CourseManager.h"

#include <fstream>
#include <string>
#include <vector>
#include <cctype>
#include <set>
#include <algorithm>

using namespace std;

vector<string> CourseManager::ExtractCourses(
    const string& line)
{
    vector<string> courses;

    for (size_t i = 0; i < line.length(); i++)
    {
        // Look for department code
        if (i + 8 < line.length() &&
            isupper(line[i]) &&
            isupper(line[i + 1]) &&
            isupper(line[i + 2]) &&
            isupper(line[i + 3]) &&
            line[i + 4] == ' ')
        {
            string course;

            course += line[i];
            course += line[i + 1];
            course += line[i + 2];
            course += line[i + 3];
            course += ' ';

            size_t j = i + 5;

            while (j < line.length() &&
                (isdigit(line[j]) ||
                    isalpha(line[j])))
            {
                course += line[j];
                j++;
            }

            courses.push_back(course);
        }
    }

    return courses;
}

bool CourseManager::LoadCourses(const string& filename)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        return false;
    }

    string line;
    string currentCourse;

    while (getline(file, line))
    {
        if (line.find('(') != string::npos && line.find(')') != string::npos)
        {
            Course course;

            size_t leftParen = line.find('(');

            size_t rightParen = line.find(')');

            currentCourse = line.substr(0, leftParen);

            while (!currentCourse.empty() && currentCourse.back() == ' ')
            {
                currentCourse.pop_back();
            }

            course.courseID = currentCourse;

            string unitsString =
                line.substr(
                    leftParen + 1,
                    rightParen - leftParen - 1);

            if (unitsString.find('-') == string::npos)
            {
                course.units = stoi(unitsString);
            }

            courseMap[currentCourse] = course;
        }

        else if (line.find("Prerequisite") != string::npos)
        {
            if (line.find("N/A") != string::npos)
            {
                continue;
            }

            Course& course = courseMap[currentCourse];

            string prereqText =
                line.substr(line.find(':') + 1);

            size_t start = 0;

            while (start < prereqText.length())
            {
                size_t end = prereqText.find(';', start);

                string optionText = prereqText.substr(
                    start,
                    end == string::npos
                    ? string::npos
                    : end - start
                );

                vector<string> option =
                    ExtractCourses(optionText);

                if (!option.empty())
                {
                    course.prerequisiteOptions.push_back(option);

                    for (const auto& prereq : option)
                    {
                        course.prerequisites.push_back(prereq);
                    }
                }

                if (end == string::npos)
                    break;

                start = end + 1;
            }
        }

        else if (line.find("Corequisite") != string::npos)
        {
            if (line.find("N/A") != string::npos)
            {
                continue;
            }

            vector<string> coreqs = ExtractCourses(line);

            for (const auto& coreq : coreqs)
            {
                courseMap[currentCourse]
                    .corequisites
                    .push_back(coreq);
            }
        }
    }

    file.close(); 

    return true;
}

bool CourseManager::LoadMajor(const string& major)
{
    //Allows the user to type uppercase and lowercase letters when entering their major

    string tempMajor = major;

    for (char& ch : tempMajor)
    {
        ch = static_cast<char>(
            tolower(
                static_cast<unsigned char>(ch)));
    }
     
    //Science and Technology Majors in ST
    if (tempMajor == "computer science")
    {
        courseMap.clear();
        return LoadCourses(
            "Data\\ComputerScienceMajorClasses.txt");
    }

    if (tempMajor == "biology")
    {
        courseMap.clear();
        return LoadCourses(
            "Data\\BiologyMajorClasses.txt");
    }

    if (tempMajor == "chemistry")
    {
        courseMap.clear();
        return LoadCourses(
            "Data\\ChemistryMajorClasses.txt");
    }

    if (tempMajor == "physics")
    {
        courseMap.clear();
        return LoadCourses(
            "Data\\PhysicsMajorCLasses.txt");
    }

    if (tempMajor == "biochemistry")
    {
        courseMap.clear();
        return LoadCourses(
            "Data\\BiochemistryMajorClasses.txt");
    }

    if (tempMajor == "geology")
    {
        courseMap.clear();
        return LoadCourses(
            "Data\\GeologyMajorClasses.txt");
    }

    //Mathematics Majors in EM
    if (tempMajor == "pure mathematics")
    {
        courseMap.clear();
        return LoadCourses(
            "Data\\PureMathematicsMajorClasses.txt");
    }

    if (tempMajor == "statistics")
    {
        courseMap.clear();
        return LoadCourses(
            "Data\\StatisticsMathematicsMajorClasses.txt");
    }

    if (tempMajor == "actuarial science")
    {
        courseMap.clear();
        return LoadCourses(
            "Data\\ActurialMathematicsMajorClasses.txt");
    }

    if (tempMajor == "applied mathematics")
    {
        courseMap.clear();
        return LoadCourses(
            "Data\\AppliedMathematicsMajorClasses.txt");
    }

    if (tempMajor == "teaching mathematics")
    {
        courseMap.clear();
        return LoadCourses(
            "Data\\TeachingMathematicsMajorClasses.txt");
    }

    //Engineering Majors in EM
    if (tempMajor == "mechanical engineering")
    {
        courseMap.clear();
        return LoadCourses(
            "Data\\MechanicalEngineeringMajorClasses.txt");
    }

    if (tempMajor == "electrical engineering")
    {
        courseMap.clear();
        return LoadCourses(
            "Data\\ElectricalEngineeringMajorClasses.txt");
    }

    if (tempMajor == "computer engineering")
    {
        courseMap.clear();
        return LoadCourses(
            "Data\\ComputerEngineeringMajorClasses.txt");
    }

    if (tempMajor == "engineering")
    {
        courseMap.clear();
        return LoadCourses(
            "Data\\EngineeringMajorClasses.txt");
    }
    
    return false;
}


Course* CourseManager::GetCourse(const string& courseID)
{
    auto it = courseMap.find(courseID);

    if (it != courseMap.end())
    {
        return &(it->second);
    }

    return nullptr;
}

map<string, Course>& CourseManager::GetCourses()
{
    return courseMap;
}

bool CourseManager::AddCourseToSchedule(const string& courseID)
{
    // Maximum 4 classes for each major

    if (studentSchedule.size() >= 4)
    {
        return false;
    }

    auto it = courseMap.find(courseID);

    if (it == courseMap.end())
    {
        return false;
    }

    // Prevent duplicates

    for (const auto& course : studentSchedule)
    {
        if (course.courseID
            == courseID)
        {
            return false;
        }
    }

    studentSchedule.push_back(it->second); 

    return true;
}

vector<Course>& CourseManager::GetSchedule()
{
    return studentSchedule;
}

void CourseManager::ClearSchedule()
{
    studentSchedule.clear();
}

bool CourseManager::GetPrerequisiteOrder(
    const vector<string>& selectedCourses,
    vector<string>& orderedCourses) const
{
    orderedCourses.clear();

    // Remove duplicate selections
    set<string> selected(
        selectedCourses.begin(),
        selectedCourses.end()
    );

    // Track prerequisite dependencies
    map<string, int> inDegree;

    map<string, set<string>> graph;

    for (const auto& course : selected)
    {
        inDegree[course] = 0;
    }

    // Build prerequisite relationships
    for (const auto& courseID : selected)
    {
        auto it = courseMap.find(courseID);

        if (it == courseMap.end())
            return false;

        const Course& course = it->second;

        vector<string> bestOption;
        int bestCount = -1;

        // Find the alternative with the most
        // prerequisites included in the selection
        for (const auto& option :
            course.prerequisiteOptions)
        {
            vector<string> selectedPrereqs;

            for (const auto& prereq : option)
            {
                if (selected.count(prereq))
                {
                    selectedPrereqs.push_back(prereq);
                }
            }

            if (
                (int)selectedPrereqs.size() > bestCount ||
                (
                    (int)selectedPrereqs.size() == bestCount &&
                    selectedPrereqs.size() < bestOption.size()
                    )
                )
            {
                bestCount =
                    (int)selectedPrereqs.size();

                bestOption = selectedPrereqs;
            }
        }

        // Create prerequisite connections
        for (const auto& prereq : bestOption)
        {
            if (prereq != courseID &&
                graph[prereq].insert(courseID).second)
            {
                inDegree[courseID]++;
            }
        }
    }

    // Find courses with no outstanding
    // prerequisites in the selected group
    set<string> ready;

    for (const auto& entry : inDegree)
    {
        if (entry.second == 0)
        {
            ready.insert(entry.first);
        }
    }

    // Topological sorting
    while (!ready.empty())
    {
        string current = *ready.begin();

        ready.erase(ready.begin());

        orderedCourses.push_back(current);

        for (const auto& next : graph[current])
        {
            inDegree[next]--;

            if (inDegree[next] == 0)
            {
                ready.insert(next);
            }
        }
    }

    // Detect circular dependencies
    return orderedCourses.size() == selected.size();
}