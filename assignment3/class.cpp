#include "class.h"

Student::Student() {
    name = "";
    id = 0;
    age = 0;
    gender = "";
    email = "";
    phone = "";
    address = "";
    city = "";
    state = "";
    country = "";
}

Student::Student(std::string name, int id, int age, std::string gender, std::string email, std::string phone, std::string address, std::string city, std::string state, std::string country) {
    this->name = name;
    this->id = id;
    this->age = age;
    this->gender = gender;
    this->email = email;
    this->phone = phone;
    this->address = address;
    this->city = city;
    this->state = state;
    this->country = country;
}

Student::~Student() {
    std::cout << "Student destructor called" << std::endl;
}

void Student::setName(std::string name) {
    this->name = name;
}

void Student::setId(int id) {
    this->id = id;
}

void Student::setAge(int age) {
    validateAge(age);
    this->age = age;
}

void Student::setGender(std::string gender) {
    this->gender = gender;
}

void Student::setEmail(std::string email) {
    this->email = email;
}

void Student::setPhone(std::string phone) {
    this->phone = phone;
}

void Student::setAddress(std::string address) {
    this->address = address;
}

void Student::setCity(std::string city) {
    this->city = city;
}

void Student::setState(std::string state) {
    this->state = state;
}

void Student::setCountry(std::string country) {
    this->country = country;
}

void Student::validateAge(int age) {
    if (age < 0) {
        throw std::invalid_argument("Age cannot be negative");
    }
}

std::string Student::getName() const {
    return name;
}

int Student::getId() const {
    return id;
}

int Student::getAge() const {
    return age;
}

std::string Student::getGender() const {
    return gender;
}

std::string Student::getEmail() const {
    return email;
}

std::string Student::getPhone() const {
    return phone;
}

std::string Student::getAddress() const {
    return address;
}

std::string Student::getCity() const {
    return city;
}

std::string Student::getState() const {
    return state;
}

std::string Student::getCountry() const {
    return country;
}

void Student::display() {
    std::cout << "Name: " << name << std::endl;
    std::cout << "ID: " << id << std::endl;
    std::cout << "Age: " << age << std::endl;
    std::cout << "Gender: " << gender << std::endl;
    std::cout << "Email: " << email << std::endl;
    std::cout << "Phone: " << phone << std::endl;
    std::cout << "Address: " << address << std::endl;
    std::cout << "City: " << city << std::endl;
    std::cout << "State: " << state << std::endl;
    std::cout << "Country: " << country << std::endl;
}