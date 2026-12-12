#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

template <typename T> class LinkedList
{
  public:
    // Constructor
    LinkedList()
    {
        head_ = nullptr;
        tail_ = nullptr;
        size_ = 0;
    }

    // Copy constructor
    LinkedList(const LinkedList& other)
    {
        head_ = nullptr;
        tail_ = nullptr;
        size_ = 0;
        Node* it = other.head_;
        while (it != nullptr)
        {
            push_back(it->value);
            it = it->next;
        }
    }

    // Move constructor
    LinkedList(LinkedList&& other) noexcept
    {
        head_ = std::exchange(other.head_, nullptr);
        tail_ = std::exchange(other.tail_, nullptr);
        size_ = other.size_;
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }

    // Deconstructor
    ~LinkedList()
    {
        Node* it = head_;
        while (it != nullptr)
        {
            Node* next = it->next;
            delete it;
            it = next;
        }
        head_ = nullptr;
        tail_ = nullptr;
        size_ = 0;
    }

    // Copy assignment
    LinkedList& operator=(const LinkedList& other)
    {
        if (this == &other)
            return *this;
        Node* it1 = head_;
        while (it1 != nullptr)
        {
            Node* next = it1->next;
            delete it1;
            it1 = next;
        }
        head_ = nullptr;
        tail_ = nullptr;
        size_ = 0;
        Node* it2 = other.head_;
        while (it2 != nullptr)
        {
            push_back(it2->value);
            it2 = it2->next;
        }
        return *this;
    }

    // Move assignment
    LinkedList& operator=(LinkedList&& other) noexcept
    {
        if (this == &other)
            return *this;
        Node* it = head_;
        while (it != nullptr)
        {
            Node* next = it->next;
            delete it;
            it = next;
        }
        head_ = std::exchange(other.head_, nullptr);
        tail_ = std::exchange(other.tail_, nullptr);
        size_ = other.size_;
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
        return *this;
    }

    std::size_t size() const
    {
        return size_;
    }

    void push_back(const T& value)
    {
        Node* n = new Node{value, nullptr};
        if (head_ == nullptr)
        {
            head_ = n;
            tail_ = n;
        }
        else
        {
            tail_->next = n;
            tail_ = n;
        }
        size_++;
    }

    void push_front(const T& value)
    {
        Node* n = new Node{value, nullptr};
        if (head_ == nullptr)
        {
            head_ = n;
            tail_ = n;
        }
        else
        {
            n->next = head_;
            head_ = n;
        }
        size_++;
    }

    // Undefined behaviour on empty list
    T& front()
    {
        return head_->value;
    }

    const T& front() const
    {
        return head_->value;
    }

    // Undefined behaviour on empty list
    T& back()
    {
        return tail_->value;
    }

    const T& back() const
    {
        return tail_->value;
    }

    bool empty() const
    {
        return size_ == 0;
    }

    void print() const
    {
        Node* it = head_;
        while (it != nullptr)
        {
            std::cout << it->value << std::endl;
            it = it->next;
        }
    }

    // Pop on empty does nothing
    void pop_front()
    {
        if (head_ != nullptr)
        {
            if (size_ == 1)
            {
                delete head_;
                head_ = nullptr;
                tail_ = nullptr;
                size_ = 0;
            }
            else
            {
                Node* n = head_;
                head_ = n->next;
                size_--;
                delete n;
            }
        }
    }

    // Pop on empty does nothing
    // Time complexity is O(n) because nodes only point forward which makes me iterate through entire list to get the
    // node before tail_.
    void pop_back()
    {
        if (tail_ != nullptr)
        {
            if (size_ == 1)
            {
                delete head_;
                head_ = nullptr;
                tail_ = nullptr;
                size_ = 0;
            }
            else
            {
                Node* it = head_;
                Node* behind = nullptr;
                while (it->next != nullptr)
                {
                    behind = it;
                    it = it->next;
                }
                behind->next = nullptr;
                tail_ = behind;
                size_--;
                delete it;
            }
        }
    }

    T& at(std::size_t index)
    {
        if (index >= size_)
        {
            throw std::out_of_range("Invalid index: " + std::to_string(index));
        }
        else
        {
            Node* n = head_;
            for (std::size_t i = 0; i < index; i++)
            {
                n = n->next;
            }
            return n->value;
        }
    }

    const T& at(std::size_t index) const
    {
        if (index >= size_)
        {
            throw std::out_of_range("Invalid index: " + std::to_string(index));
        }
        else
        {
            Node* n = head_;
            for (std::size_t i = 0; i < index; i++)
            {
                n = n->next;
            }
            return n->value;
        }
    }

    void clear()
    {
        Node* n = head_;
        while (n != nullptr)
        {
            Node* tmp = n->next;
            delete n;
            n = tmp;
        }
        head_ = nullptr;
        tail_ = nullptr;
        size_ = 0;
    }

  private:
    struct Node
    {
        T value;
        Node* next;
    };

    Node* head_;
    Node* tail_;
    std::size_t size_;
};

int g_failures = 0;

void check(bool condition, const std::string& description)
{
    std::cout << (condition ? "  PASS  " : "  FAIL  ") << description << std::endl;
    if (!condition)
    {
        g_failures++;
    }
}

// True if the list holds exactly these values, in this order.
bool hasValues(const LinkedList<int>& list, std::initializer_list<int> expected)
{
    if (list.size() != expected.size())
    {
        return false;
    }
    std::size_t i = 0;
    for (int value : expected)
    {
        if (list.at(i) != value)
        {
            return false;
        }
        i++;
    }
    return true;
}

void testBasics()
{
    std::cout << "Exercise 1: basics" << std::endl;

    LinkedList<int> list1;
    check(list1.size() == 0, "new linked list is empty");
    list1.push_back(1);
    list1.push_back(2);
    list1.push_back(3);
    list1.push_back(4);
    list1.push_back(5);
    check(list1.size() == 5 && list1.front() == 1 && list1.back() == 5, "linked list got elements pushed back");
    list1.push_front(0);
    check(list1.size() == 6 && list1.front() == 0 && list1.back() == 5, "linked list got elements pushed front");
    list1.print();
}

void testEdgeSizes()
{
    std::cout << "Exercise 1: edge sizes" << std::endl;

    LinkedList<int> empty;
    check(empty.size() == 0 && empty.empty(), "empty list");

    LinkedList<int> one;
    one.push_back(42);
    check(one.size() == 1 && one.front() == 42 && one.back() == 42, "one element: front and back are the same");

    LinkedList<int> e;
    e.pop_front();
    e.pop_back();
    check(e.size() == 0 && e.empty(), "pop on empty list does nothing");
}

void testRemovalAndSafeAccess()
{
    std::cout << "Exercise 2: removal and safe access" << std::endl;

    LinkedList<int> list1;
    for (int i = 0; i < 10; i++)
    {
        list1.push_back(i);
    }
    check(list1.size() == 10 && list1.front() == 0 && list1.back() == 9, "linked list created");
    list1.pop_front();
    check(list1.size() == 9 && list1.front() == 1 && list1.back() == 9, "element at the front popped");
    list1.pop_back();
    check(list1.size() == 8 && list1.front() == 1 && list1.back() == 8, "element at the back popped");
    list1.pop_front();
    list1.pop_back();
    list1.pop_front();
    list1.pop_back();
    list1.pop_front();
    list1.pop_back();
    list1.pop_front();
    list1.pop_back();
    check(list1.size() == 0, "linked list is empty");

    list1.push_back(7);
    list1.push_back(8);
    check(list1.size() == 2 && list1.front() == 7 && list1.back() == 8, "push_back works after popping until empty");

    list1.pop_front();
    list1.pop_front();
    check(list1.size() == 0, "linked list emptied with pop_front");
    list1.push_back(9);
    check(list1.size() == 1 && list1.front() == 9 && list1.back() == 9,
          "push_back works after pop_front emptied the list");
}

void testAtAndClear()
{
    std::cout << "Exercise 2: at and clear" << std::endl;

    LinkedList<int> list1;
    for (int i = 10; i < 15; i++)
    {
        list1.push_back(i);
    }
    check(list1.at(0) == 10, "at(0) returns the first element");
    check(list1.at(2) == 12, "at(2) returns a middle element");
    check(list1.at(4) == 14, "at(size - 1) returns the last element");

    list1.at(1) = 99;
    check(list1.at(1) == 99, "at() returns a reference that can modify the element");

    const LinkedList<int>& constList = list1;
    check(constList.at(0) == 10 && constList.at(4) == 14, "const at() returns first and last elements");

    bool threw = false;
    try
    {
        list1.at(5);
    }
    catch (const std::out_of_range&)
    {
        threw = true;
    }
    check(threw, "at(size) throws std::out_of_range");

    LinkedList<int> emptyList;
    threw = false;
    try
    {
        emptyList.at(0);
    }
    catch (const std::out_of_range&)
    {
        threw = true;
    }
    check(threw, "at(0) on an empty list throws std::out_of_range");

    list1.clear();
    check(list1.size() == 0 && list1.empty(), "clear() empties the list");

    list1.push_back(1);
    list1.push_back(2);
    check(list1.size() == 2 && list1.front() == 1 && list1.back() == 2, "push_back works after clear()");

    emptyList.clear();
    check(emptyList.size() == 0, "clear() on an empty list does nothing");

    list1.clear();
    list1.clear();
    check(list1.size() == 0, "clear() twice in a row is safe");
}

void testCopyConstructor()
{
    std::cout << "Exercise 3: copy constructor" << std::endl;

    LinkedList<int> original;
    original.push_back(1);
    original.push_back(2);
    original.push_back(3);

    LinkedList<int> copy(original);
    check(hasValues(copy, {1, 2, 3}), "copy has the same values and size");
    check(copy.front() == 1 && copy.back() == 3, "copy's front and back are correct");

    copy.at(0) = 99;
    copy.push_back(4);
    check(hasValues(original, {1, 2, 3}), "changing the copy does not change the original");
    check(hasValues(copy, {99, 2, 3, 4}), "copy keeps its own changes");

    original.pop_front();
    check(hasValues(copy, {99, 2, 3, 4}), "changing the original does not change the copy");

    LinkedList<int> empty;
    LinkedList<int> emptyCopy(empty);
    check(emptyCopy.size() == 0 && emptyCopy.empty(), "copy of an empty list is empty");
    emptyCopy.push_back(5);
    check(hasValues(emptyCopy, {5}) && empty.empty(), "push_back on a copy of an empty list works");

    LinkedList<int> one;
    one.push_back(7);
    LinkedList<int> oneCopy(one);
    check(hasValues(oneCopy, {7}) && oneCopy.front() == oneCopy.back(), "copy of a one-element list");
}

void testMoveConstructor()
{
    std::cout << "Exercise 3: move constructor" << std::endl;

    LinkedList<int> source;
    source.push_back(1);
    source.push_back(2);
    source.push_back(3);

    LinkedList<int> moved(std::move(source));
    check(hasValues(moved, {1, 2, 3}), "moved-to list has the elements");
    check(moved.front() == 1 && moved.back() == 3, "moved-to list's front and back are correct");
    check(source.size() == 0 && source.empty(), "moved-from list is empty");

    source.push_back(10);
    check(hasValues(source, {10}) && hasValues(moved, {1, 2, 3}),
          "moved-from list can be reused without affecting the new list");

    LinkedList<int> empty;
    LinkedList<int> movedEmpty(std::move(empty));
    check(movedEmpty.empty() && empty.empty(), "moving an empty list gives two empty lists");

    check(std::is_nothrow_move_constructible_v<LinkedList<int>>, "move constructor is noexcept");
}

void testCopyAssignment()
{
    std::cout << "Exercise 3: copy assignment" << std::endl;

    LinkedList<int> source;
    source.push_back(1);
    source.push_back(2);
    source.push_back(3);

    // The target already has nodes: they must be freed (the sanitizer reports a leak if not).
    LinkedList<int> target;
    target.push_back(100);
    target.push_back(200);
    target = source;
    check(hasValues(target, {1, 2, 3}), "copy-assign into a non-empty list replaces its contents");
    check(target.front() == 1 && target.back() == 3, "front and back are correct after copy-assign");

    target.at(0) = 99;
    check(hasValues(source, {1, 2, 3}), "changing the target does not change the source");

    LinkedList<int> empty;
    target = empty;
    check(target.size() == 0 && target.empty(), "copy-assign an empty list empties the target");
    target.push_back(5);
    check(hasValues(target, {5}), "push_back works after copy-assigning an empty list");

    LinkedList<int> fromEmpty;
    fromEmpty = source;
    check(hasValues(fromEmpty, {1, 2, 3}), "copy-assign into an empty list");

    // Written through a reference so the compiler does not warn about self-assignment.
    LinkedList<int>& sameList = source;
    source = sameList;
    check(hasValues(source, {1, 2, 3}), "self-assignment leaves the list unchanged");

    LinkedList<int> a;
    LinkedList<int> b;
    a.push_back(0);
    a = b = source;
    check(hasValues(a, {1, 2, 3}) && hasValues(b, {1, 2, 3}), "chained copy assignment (a = b = c)");
}

void testMoveAssignment()
{
    std::cout << "Exercise 3: move assignment" << std::endl;

    LinkedList<int> source;
    source.push_back(1);
    source.push_back(2);
    source.push_back(3);

    // The target already has nodes: they must be freed (the sanitizer reports a leak if not).
    LinkedList<int> target;
    target.push_back(100);
    target.push_back(200);
    target = std::move(source);
    check(hasValues(target, {1, 2, 3}), "move-assign into a non-empty list replaces its contents");
    check(target.front() == 1 && target.back() == 3, "front and back are correct after move-assign");
    check(source.size() == 0 && source.empty(), "moved-from list is empty");

    source.push_back(10);
    check(hasValues(source, {10}) && hasValues(target, {1, 2, 3}),
          "moved-from list can be reused without affecting the target");

    LinkedList<int> empty;
    target = std::move(empty);
    check(target.empty() && empty.empty(), "move-assign an empty list empties the target");

    // Written through a reference so the compiler does not warn about self-move.
    LinkedList<int> self;
    self.push_back(4);
    self.push_back(5);
    LinkedList<int>& sameList = self;
    self = std::move(sameList);
    check(hasValues(self, {4, 5}), "self-move-assignment leaves the list unchanged");

    LinkedList<int> a;
    LinkedList<int> b;
    LinkedList<int> c;
    c.push_back(6);
    a = b = std::move(c);
    check(hasValues(a, {6}) && hasValues(b, {6}), "chained assignment uses the returned reference");

    check(std::is_nothrow_move_assignable_v<LinkedList<int>>, "move assignment is noexcept");
}

int main()
{
    testBasics();
    testEdgeSizes();
    testRemovalAndSafeAccess();
    testAtAndClear();
    testCopyConstructor();
    testMoveConstructor();
    testCopyAssignment();
    testMoveAssignment();

    return g_failures == 0 ? 0 : 1;
}