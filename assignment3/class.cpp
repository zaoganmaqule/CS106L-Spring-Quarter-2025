#include <iostream>
#include "class.h"

Person::Person() {
    this->m_Age = 0;
    this->m_Name = "";
}

Person::Person(const Person &p) {
    this->m_Age = p.m_Age;
    this->m_Name = p.m_Name;
}

Person::~Person() {
    this->m_Age = 0;
    this->m_Name = "";
}

int Person::get_m_Age() const{
    return this->m_Age;
}

std::string Person::get_m_Name() const{
    return this->m_Name;
}

void Person::set_m_Age(int age) {
    this->m_Age = age;
}

void Person::set_m_Name(std::string name) {
    this->m_Name = name;
}

void Person::printf_Info() const{
    std::cout << "info: " << this->m_Name << ", " << this->m_Age << std::endl;
}
