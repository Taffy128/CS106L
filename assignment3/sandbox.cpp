/*
 * CS106L Assignment 3: Make a Class
 * Created by Fabio Ibanez with modifications by Jacob Roberts-Baca.
 */
#include "class.h"

void sandbox() {
  // STUDENT TODO: Construct an instance of your class!
  const std::string my_name = "ACE Taffy";
  int my_id = 123456;
  int my_age = 18;
  std::string my_gender = "female";
  std::string my_email = "ace.taffy@qq.com";
  std::string my_phone = "5555555";
  std::string my_address = "tangrenjie";
  std::string my_city = "Fujian";
  std::string my_state = "CA";
  std::string my_country = "CN";
  Student student(my_name, my_id, my_age, my_gender, my_email, my_phone, my_address, my_city, my_state, my_country);

  student.display();
}