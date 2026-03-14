#include "libs.hpp"

class Course
{
    public:
        std::string title() const { return title_; }
        int credits() const { return credits_;}
        bool mandatory() const { return mandatory_;};

    public:
        Course() : title_{"Fizkult"}, credits_{2}, mandatory_{true} {}
        Course(const std::string& title, const int credits, const bool mandatory) : title_{title}, credits_{credits}, mandatory_{mandatory} {}    
    
    private:
        std::string title_;
        int credits_;
        bool mandatory_;
};

std::string Serialize(const std::vector<Course>& courses)
{
    std::string str;

    str.append("[");
    
    for (const auto& elem : courses)
    {
        str.append("\n\t{\n");
        str.append("\t\t\"title\" : \"" + elem.title() + "\",\n");
        str.append("\t\t\"credits\" : \"" + std::to_string(elem.credits()) + "\",\n");
        str.append("\t\t\"mandatory\" : \"" + std::to_string(elem.mandatory()) + "\"\n");
        str.append("\t},");
    }
    
    if(!str.empty()) str.pop_back();

    str.append("\n]");
    return str;
}

class FileSaver
{
    public:
        static void ToJson(const std::string& str)
        {
            std::ofstream file("Courses.json");
            file << str;
            file.close();
        }
};

int main()
{
    std::vector<Course> courses;

    courses.emplace_back("Math", 5, true);
    courses.emplace_back("Physics", 4, false);
    courses.emplace_back("Biology", 3, true);

    std::string json = Serialize(courses);
    std::cout << json << std::endl;

    FileSaver::ToJson(json);


    return 0;
}
