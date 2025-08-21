# 作业6：探索课程

截止日期：5月30日星期五晚上11:59

## 概述

在这个作业中，你将练习对 `std::optional` 的理解。我们将使用作业1中相同的 `courses.csv` 文件。你的任务是为此作业编写一个函数，该函数尝试在 `CourseDatabase` 对象中查找 `Course` 并返回它。
你还将探索 `std::optional` 类附带的单子操作。查看代码并复习 `CourseDatabase` 类以了解接口。

## 运行你的代码

要运行你的代码，首先需要编译它。打开终端（如果你使用VSCode，按 <kbd>Ctrl+\`</kbd> 或转到顶部的 **Terminal > New Terminal**）。然后确保你在 `assignment6/` 目录中并运行：

```sh
g++ -std=c++23 main.cpp -o main
```

假设你的代码编译时没有任何编译器错误，现在你可以执行：

```sh
./main
```

这将实际运行 `main.cpp` 中的 `main` 函数。

当你按照下面的说明操作时，我们建议间歇性地使用自动评分器进行编译/测试，以确保你在正确的轨道上！

> [!NOTE]
>
> ### Windows 用户注意
>
> 在 Windows 上，你可能需要使用以下命令编译代码：
>
> ```sh
> g++ -static-libstdc++ -std=c++23 main.cpp -o main
> ```
>
> 才能看到输出。另外，输出可执行文件可能被称为 `main.exe`，在这种情况下，你将使用以下命令运行代码：
>
> ```sh
> ./main.exe
> ```

## 第0部分：包含 `<optional>`

在 `main.cpp` 的顶部包含 `<optional>`，我们将在此作业中使用 `std::optional`！

## 第1部分：编写 `find_course` 函数

这个函数接受一个字符串 `course_title`，函数应该尝试在 `CourseDatabase` 对象的私有 `courses` 成员中查找 `course`。返回类型应该是什么？（提示：传入的 `course_title` 可能有也可能没有对应的 `Course`）

> [!NOTE]
> 你需要更改 `find_course` 返回的类型，目前是 `FillMeIn`。

## 第2部分：修改 `main` 函数

注意我们在 `main` 函数中调用 `find_course`：

```cpp
auto course = db.find_course(argv[1]);
```

现在，你需要使用[单子操作](https://en.cppreference.com/w/cpp/utility/optional)来正确填充 `output` 字符串。让我们来看看如何做到这一点。

这是你想要重现的行为，**不使用任何条件语句**如 `if` 语句：
```cpp
if (course.has_value()) {
    std::cout << "Found course: " << course->title << ","
            << course->number_of_units << "," << course->quarter << "\n";
} else {
    std::cout << "Course not found.\n";
}
```

非常简单，如果有一个课程，那么 `main` 底部的行

```cpp
std::cout << output << std::end;
```

应该产生：
```bash
Found course: <title>,<number_of_units>,<quarter>
```

如果没有课程，那么

```cpp
std::cout << output << std::end;
```

应该产生：
```bash
Course not found.
```

### 单子操作

有三个单子操作：[`and_then`](https://en.cppreference.com/w/cpp/utility/optional/and_then)、[`transform`](https://en.cppreference.com/w/cpp/utility/optional/transform) 和 [`or_else`](https://en.cppreference.com/w/cpp/utility/optional/or_else)。在讲座幻灯片中阅读每个操作的描述，并查看[标准库文档](https://en.cppreference.com/w/cpp/utility/optional)。你只需要使用2个单子操作。

你的代码最终应该看起来像这样：

```cpp
std::string output = course
    ./* 单子函数一 */ (/* ... */)
    ./* 单子函数二 */ (/* ... */)
    .value();                                  // 或者 `.value_or(...)`，见下文
```

**思考 `output` 的类型并从那里向后工作**可能会有所帮助。注意下面提示中描述的每个单子函数的作用。

> [!NOTE]  
> 回忆每个单子函数的作用。官方C++库没有很好地解释这一点，所以我们在这里包含了一个简短的参考。假设 `T` 和 `U` 是任意类型。
>
> ```cpp
> /** 
>  * 总结； 
>  * 如果有值，调用函数产生新的可选值；否则，返回空值。
>  *
>  * 传递给 `and_then` 的函数接受类型 `T` 的非可选实例并返回 `std::optional<U>`。
>  * 如果可选值有值，`and_then` 将函数应用于其值并返回结果。
>  * 如果可选值没有值（即它是 `std::nullopt`），它返回 `std::nullopt`。
>  */
> template <typename U>
> std::optional<U> std::optional<T>::and_then(std::function<std::optional<U>(T)> func);
> 
> /**
>  * 总结； 
>  * 如果存在，将函数应用于存储的值，将结果包装在可选值中，否则返回空值。
>  *
>  * 传递给 `transform` 的函数接受类型 `T` 的非可选实例并返回类型 `U` 的非可选实例。
>  * 如果可选值有值，`transform` 将函数应用于其值并返回包装在 `std::optional<U>` 中的结果。
>  * 如果可选值没有值（即它是 `std::nullopt`），它返回 `std::nullopt`。
>  */
> template <typename U>
> std::optional<U> std::optional<T>::transform(std::function<U(T)> func);
> 
> /** 
>  * 总结； 
>  * 如果可选值有值，返回可选值本身；否则，调用函数产生新的可选值。
>  *
>  * `and_then` 的反向操作。
>  * 传递给 `or_else` 的函数不接受参数并返回 `std::optional<U>`。
>  * 如果可选值有值，`or_else` 返回它。
>  * 如果可选值没有值（即它是 `std::nullopt`），`or_else` 调用函数并返回结果。
>  */
> template <typename U>
> std::optional<U> std::optional<T>::or_else(std::function<std::optional<U>(T)> func);
> ```
>
> 例如，给定一个 `std::optional<T> opt` 对象，单子操作可以如下调用：
>
> ```cpp
> opt
>   .and_then([](T value) -> std::optional<U> { return /* ... */; })
>   .transform([](T value) -> U { return /* ... */; });
>   .or_else([]() -> std::optional<U> { return /* ... */; })
> ```
>
> <sup>注意 lambda 函数中的 `->` 符号是明确写出函数返回类型的一种方式！</sup>
>
> 注意，由于每个方法都返回 `std::optional`，你可以将它们链接在一起。如果你确定可选值在链的末尾会有值，你可以调用 [`.value()`](https://en.cppreference.com/w/cpp/utility/optional/value) 来获取值。否则，你可以调用 [`.value_or(fallback)`](https://en.cppreference.com/w/cpp/utility/optional/value_or) 来获取结果或如果可选值没有值时的其他 `fallback` 值。



## 🚀 提交说明

在提交作业之前，请填写这个[简短的反馈表](https://forms.gle/cZGTbEQ8bp8awoA3A)。**完成表格是获得作业学分的必要条件。** 填写表格后，请将文件上传到正确作业标题下的 Paperless。

你的交付物应该是：

- `main.cpp`

你可以在截止日期前随意重新提交。
