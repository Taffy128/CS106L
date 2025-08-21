/*
 * CS106L 作业6：探索课程
 * 由 Haven Whitney 创建，Jacob Roberts-Baca 和 Fabio Ibanez 修改。
 */

#include <algorithm>
#include <type_traits>
#include <vector>
#include <optional>
#include <iostream>

#include "autograder/utils.hpp"

/**
 * 一个课程。这应该从作业1中很熟悉了！
 */
struct Course
{
  std::string title;
  std::string number_of_units;
  std::string quarter;

  /**
   * 你不再需要忽略这个了！我们正在为 Course 结构体定义 `==` 操作符。
   */
  bool operator==(const Course& other) const
  {
    return title == other.title && number_of_units == other.number_of_units &&
           quarter == other.quarter;
  }
};

class CourseDatabase
{
public:
  CourseDatabase(std::string filename)
  {
    auto lines = read_lines(filename);
    std::transform(lines.begin(),
                   lines.end(),
                   std::back_inserter(courses),
                   [](std::string line) {
                     auto parts = split(line, ',');
                     return Course{ parts[0], parts[1], parts[2] };
                   });
  }

  /**
   * 在数据库中查找具有给定标题的课程（如果存在）。
   * @param course_title 要查找的课程标题。
   * @return 你需要弄清楚这个！
   */
  std::optional<Course> find_course(std::string course_title)
  {
    for (const Course& course : courses) {
      if (course.title == course_title) {
        return course;
      }
    }
    return std::nullopt;
  }

private:
  std::vector<Course> courses;
};

int
main(int argc, char* argv[])
{
  static_assert(
    !std::is_same_v<std::invoke_result_t<decltype (&CourseDatabase::find_course), 
                      CourseDatabase, std::string>,
                    FillMeIn>,
    "你必须将 CourseDatabase::find_course 的返回类型改为除 FillMeIn 以外的其他类型。");

  if (argc == 2) {
    CourseDatabase db("autograder/courses.csv");
    auto course = db.find_course(argv[1]);
  
    /******************************************************** 
    学生待办：用正确的信息填充输出字符串以进行打印
    请特别注意这里的 README
    ********************************************************/

    std::string output;
    if (course.has_value()) {
        Course c = course.value();
        output = "Found course: " + c.title + "," + c.number_of_units + "," + c.quarter + "\n";
    } else {
        output = "Course not found.\n";
    }


    /********************************************************
     请不要修改此线以下的任何内容
    ********************************************************/

    std::cout << output << std::endl;
    return 0;
  }
  
  return run_autograder();
}