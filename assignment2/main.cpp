/*
 * CS106L 作业2：婚姻配对
 * 由 Haven Whitney 创建，Fabio Ibanez 和 Jacob Roberts-Baca 修改。
 *
 * 欢迎来到 CS106L 的作业2！请完成此文件中的每个学生待办事项。
 * 您不需要修改任何其他文件。
 *
 */

#include <fstream>
#include <iostream>
#include <queue>
#include <set>
#include <string>
#include <unordered_set>

std::string kYourName = "ACE Taffy"; // 别忘了更改这个！

/**
 * 接收一个文件名并返回一个包含所有申请人姓名的集合。
 *
 * @param filename  要读取的文件名。
 *                  文件的每一行将是一个申请人的姓名。
 * @returns         从文件中读取的所有申请人姓名的集合。
 *
 * @remark 可以随意更改此函数（以及下面的函数）的返回类型以使用 `std::unordered_set`。
 *         如果这样做，请确保也更改 `utils.h` 中相应的函数。
 */
std::set<std::string> get_applicants(std::string filename) {
  std::set<std::string> applicants;
  std::ifstream file(filename);
  std::string line;
  while (std::getline(file, line)) {
    applicants.insert(line);
  }
  return applicants;
}

/**
 * 通过引用接收学生姓名集合，并返回与给定学生姓名匹配的姓名队列。
 *
 * @param name      返回的姓名队列应该与此姓名具有相同的首字母。
 * @param students  学生姓名集合。
 * @return          包含指向每个匹配姓名的指针的队列。
 */
std::queue<const std::string*> find_matches(std::string name, std::set<std::string>& students) {
  std::queue<const std::string*> matches;
  for(const auto& student : students) {
    int idx = student.find(' ');
    if(student[0] == name[0] && student[idx + 1] == name[idx + 1]) {
      matches.push(&student);
    }
  }
  return matches;
}

/**
 * 接收指向可能匹配项的指针队列，并确定唯一真正的匹配！
 *
 * 您可以以任何方式实现此函数，但请尝试做一些比简单的 `pop()` 更复杂的事情。
 *
 * @param matches 可能匹配项的队列。
 * @return        您神奇的真正爱人。
 *                如果 `matches` 为空，将返回 "NO MATCHES FOUND."。
 */
std::string get_match(std::queue<const std::string*>& matches) {
  if(matches.empty()) {
    return "NO MATCHES FOUND.";
  }
  return *matches.front();
}

/* #### 请不要删除这一行！#### */
#include "autograder/utils.hpp"
