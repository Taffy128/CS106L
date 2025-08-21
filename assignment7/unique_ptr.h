#pragma once

#include <cstddef>
#include <utility>

namespace cs106l {

/**
 * @brief 一个智能指针，拥有一个对象并在其超出作用域时删除它。
 * @tparam T 要管理的对象的类型。
 * @note 这个类是 `std::unique_ptr` 的简化版本。
 */
template <typename T> class unique_ptr {
private:
  /* 学生待办：unique_ptr 必须跟踪什么数据？ */
  T* ptr;
public:
  /**
   * @brief 从给定指针构造一个新的 `unique_ptr`。
   * @param ptr 要管理的指针。
   * @note 你应该避免直接使用这个构造函数，而是使用 `make_unique()`。
   */
  unique_ptr(T* ptr) {
    /* 学生待办：实现构造函数 */
    this->ptr = ptr;
  }

  /**
   * @brief 从 `nullptr` 构造一个新的 `unique_ptr`。
   */
  unique_ptr(std::nullptr_t) {
    /* 学生待办：实现 nullptr 构造函数 */
    this->ptr = nullptr;
  }

  /**
   * @brief 构造一个空的 `unique_ptr`。
   * @note 默认情况下，`unique_ptr` 指向 `nullptr`。
   */
  unique_ptr() : unique_ptr(nullptr) {}

  /**
   * @brief 解引用 `unique_ptr` 并返回对象的引用。
   * @return 对象的引用。
   */
  T& operator*() {
    /* 学生待办：实现解引用操作符 */
    return *this->ptr;
  }

  /**
   * @brief 解引用 `unique_ptr` 并返回对象的常量引用。
   * @return 对象的常量引用。
   */
  const T& operator*() const {
    /* 学生待办：实现解引用操作符（常量版本） */
    return *this->ptr;
  }

  /**
   * @brief 返回由 `unique_ptr` 管理的对象的指针。
   * @note 这允许通过 `->` 操作符访问被管理对象的成员。
   * @return 对象的指针。
   */
  T* operator->() {
    /* 学生待办：实现箭头操作符 */
    return this->ptr;
  }

  /**
   * @brief 返回由 `unique_ptr` 管理的对象的常量指针。
   * @note 这允许通过 `->` 操作符访问被管理对象的成员。
   * @return 对象的常量指针。
   */
  const T* operator->() const {
    /* 学生待办：实现箭头操作符 */
    return this->ptr;
  }

  /**
   * @brief 返回 `unique_ptr` 是否非空。
   * @note 这允许我们在 if 语句中使用 `unique_ptr`。
   * @return 如果 `unique_ptr` 非空则返回 `true`，否则返回 `false`。
   */
  operator bool() const {
    /* 学生待办：实现布尔转换操作符 */
    return this->ptr != nullptr;
  }

  /** 学生待办：在下面的空间中，请执行以下操作：
   * - 实现析构函数
   * - 删除拷贝构造函数
   * - 删除拷贝赋值操作符
   * - 实现移动构造函数
   * - 实现移动赋值操作符
   */
  ~unique_ptr(){
    delete ptr;
  }
  unique_ptr(const unique_ptr& other) = delete;
  unique_ptr& operator=(const unique_ptr& other) = delete;
  unique_ptr(unique_ptr&& other){
    this->ptr = other.ptr;
    other.ptr = nullptr;
  }
  unique_ptr& operator=(unique_ptr&& other) {
    if(this != &other){
        delete this->ptr;
        this->ptr = other.ptr;
        other.ptr = nullptr;
    }
    return *this;
  }
};

/**
 * @brief 为具有给定参数的类型创建一个新的 unique_ptr。
 * @example auto ptr = make_unique<int>(5);
 * @tparam T 要创建 unique_ptr 的类型。
 * @tparam Args 要传递给 T 构造函数的参数类型。
 * @param args 要传递给 T 构造函数的参数。
 */
template <typename T, typename... Args> 
unique_ptr<T> make_unique(Args&&... args) {
  return unique_ptr<T>(new T(std::forward<Args>(args)...));
}

}