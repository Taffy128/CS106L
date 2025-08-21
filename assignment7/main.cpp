/*
 * CS106L 作业7：智能指针
 * 由 Jacob Roberts-Baca 创建。
 */

#include <functional>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <vector>

#include "unique_ptr.h"

/**
 * @brief 一个单链表节点，通过使用 `unique_ptr` 管理指向下一个节点的指针来自动释放自身。
 * @tparam T 存储在节点中的值的类型。
 *
 * @note 为了完成作业，不需要对这个结构体进行任何修改！
 */
template <typename T> struct ListNode {

  /** @brief 存储在此节点中的值。 */
  T value;

  /** @brief 指向下一个节点的智能指针。可能为空。 */
  cs106l::unique_ptr<ListNode<T>> next;

  /**
   * @brief 构造一个单元素链表，将 `next` 设置为 `nullptr`。
   * @param value 要存储在节点中的值。
   */
  ListNode(T value) : value(value), next(nullptr) {
    /* 这行代码只是为了日志记录，这样我们就能看到构造函数何时运行！ */
    std::cout << "Constructing node with value '" << value << "'\n";
  }

  ~ListNode() {
    /* 这行代码只是为了日志记录，这样我们就能看到析构函数何时运行！ */
    std::cout << "Destructing node with value '" << value << "'\n";
  }
};

/**
 * @brief 从值向量创建一个单链表。
 * @param values 要存储在链表中的值。
 * @return 指向链表头部的 `unique_ptr`。
 */
template <typename T> cs106l::unique_ptr<ListNode<T>> create_list(const std::vector<T>& values) {
  /* 学生待办：实现这个方法 */
  cs106l::unique_ptr<ListNode<T>> head = nullptr;
  for (size_t i = values.size(); i-- > 0;) {
    cs106l::unique_ptr<ListNode<T>> node = cs106l::make_unique<ListNode<T>>(values[i]);
    node->next = std::move(head);
    head = std::move(node);
  }
  return head;
}

/**
 * @brief 对链表中的每个元素应用一个函数。
 * @tparam T 存储在链表中的值的类型。
 * @tparam Func 要应用的函数的类型。
 * @param head 链表的头部。
 * @paragraph func 要应用到每个元素的函数。
 */
template <typename T, typename Func>
void map_list(const cs106l::unique_ptr<ListNode<T>>& head, const Func& func) {
  if (!head)
    return;
  func(head->value);
  map_list(head->next, func);
}

/**
 * @brief 使用 `unique_ptr` 的单链表示例。
 */
void linked_list_example() {
  std::vector<std::string> names{"Jacob", "Fabio", "Keith", "Chris", "Sean"};
  auto head = create_list(names);
  map_list(head, [](const std::string& name) { std::cout << name << "\n"; });
}

#include "autograder/utils.hpp"