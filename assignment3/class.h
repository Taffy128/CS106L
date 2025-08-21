#include <bits/stdc++.h>

class Student {
    private:
        std::string name;
        int id;
        int age;
        std::string gender;
        std::string email;
        std::string phone;
        std::string address;
        std::string city;
        std::string state;
        std::string country;
        
        void validateAge(int age);
    public:
        Student();
        Student(std::string name, int id, int age, std::string gender, std::string email, std::string phone, std::string address, std::string city, std::string state, std::string country);
        void setName(std::string name);
        void setId(int id);
        void setAge(int age);
        void setGender(std::string gender);
        void setEmail(std::string email);
        void setPhone(std::string phone);
        void setAddress(std::string address);
        void setCity(std::string city);
        void setState(std::string state);
        void setCountry(std::string country);
        std::string getName() const;
        int getId() const;
        int getAge() const;
        std::string getGender() const;
        std::string getEmail() const;
        std::string getPhone() const;
        std::string getAddress() const;
        std::string getCity() const;
        std::string getState() const;
        std::string getCountry() const;
        void display();
        ~Student();
};
