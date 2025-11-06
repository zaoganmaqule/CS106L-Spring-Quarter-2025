#pragma once

#include <string>

class Person {
public:
    Person(int age, std::string name) : m_Age(age), m_Name(name) {

    }

    Person();

    Person(const Person &p);

    ~Person();

    int get_m_Age() const;

    std::string get_m_Name() const;

    void set_m_Age(int age);

    void set_m_Name(std::string name);

private:
    int m_Age;
    std::string m_Name;

    void printf_Info() const;

};
