#include "libs.hpp"

class Student
{
    public:
        void Info() 
        { 
            std::cout << 
            "Name: " << name_ << std::endl <<
            "Age: " << age_ << std::endl <<
            "Gpa: " << gpa_ << std::endl; 
        }
    public:
        std::string name() const { return name_; }
        int age() const { return age_; }
        int gpa() const { return gpa_; }
    public:
        Student() : name_{"Zaven"}, age_{18}, gpa_{10} {}
        Student(const std::string& name, int age, int gpa) : name_{name}, age_{age}, gpa_{gpa} {}  
    private:
        std::string name_;
        int age_;
        int gpa_;
};

class Formating
{
    public:
        static std::string JsonToStr(const std::string& fname)
        {
            std::ifstream file(fname);
            std::string json_buffer;
            std::string str;
            
            while (std::getline(file, json_buffer))
            {
                str.append(json_buffer);
            }

            return str;
        }
};

void Deserialize(std::vector<Student>& Students, const std::string& json)
{
    for (size_t i = 0; i < json.size(); ++i)
    {
        if (json[i] == '{')
        {
            
            std::string name;
            while (json[i] != '"') ++i; ++i;
            while (json[i] != '"') ++i; ++i;
            while (json[i] != '"') ++i; ++i;
            while (json[i] != '"') name += json[i++]; ++i;

            std::string age;
            while (json[i] != '"') ++i; ++i;
            while (json[i] != '"') ++i; ++i;
            while (json[i] != '"') ++i; ++i;
            while (json[i] != '"') age += json[i++]; ++i;
            
            std::string gpa;
            while (json[i] != '"') ++i; ++i;
            while (json[i] != '"') ++i; ++i;
            while (json[i] != '"') ++i; ++i;
            while (json[i] != '"') gpa += json[i++]; ++i;

            Students.emplace_back(name, std::stoi(age), std::stoi(gpa));
        }
    }
}

// Assuming Student and Deserialize are already defined

int main()
{
    // Ready-made JSON string (simple, for testing)
    std::string json = Formating::JsonToStr("test.json");

    std::vector<Student> students;

    Deserialize(students, json);

    // Print all students
    for (auto& s : students)
    {
        s.Info();
        std::cout << "------------------\n";
    }

    return 0;
}