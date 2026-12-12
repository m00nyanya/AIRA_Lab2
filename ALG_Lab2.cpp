#include <gtest/gtest.h>
#include <string>
#include <vector>
#include "DArray.h"

TEST(ArrayTest, StringsReallocationAndRemoval) {

    Array<std::string> arr(2); 

    for (int i = 0; i < 10; ++i) {
        arr.insert(std::string(30, static_cast<char>('A' + i)));
    }

    ASSERT_EQ(arr.size(), 10);
    for (int i = 0; i < 10; ++i) {
        EXPECT_EQ(arr[i], std::string(30, static_cast<char>('A' + i)));
    }

    arr.insert(5, std::string(30, 'Z'));
    arr.remove(0);

    EXPECT_EQ(arr.size(), 10);
    EXPECT_EQ(arr[0], std::string(30, 'B')); 
    EXPECT_EQ(arr[4], std::string(30, 'Z')); 
}


TEST(ArrayTest, CopyMoveAndAssignment) {
    Array<std::string> a(2);
    a.insert("one");
    a.insert("two");
    a.insert("three");

    Array<std::string> copy(a);
    copy[0] = "modified";
    EXPECT_EQ(a[0], "one");
    EXPECT_EQ(copy[0], "modified");

    Array<std::string> assigned;
    assigned.insert("old_garbage");
    assigned = a;
    ASSERT_EQ(assigned.size(), 3);
    EXPECT_EQ(assigned[1], "two");
    EXPECT_EQ(a[1], "two"); 

    Array<std::string> moved(std::move(a));
    EXPECT_EQ(moved.size(), 3);
    EXPECT_EQ(a.size(), 0);

    a.insert("reborn");
    EXPECT_EQ(a.size(), 1);
    EXPECT_EQ(a[0], "reborn");
}

TEST(ArrayTest, IteratorsFullPass) {
    Array<int> arr;
    arr.insert(10);
    arr.insert(20);
    arr.insert(30);

    for (auto it = arr.iterator(); it.hasNext(); it.next()) {
        it.set(it.get() + 5);
    }

    std::vector<int> forward_res;
    const Array<int>& const_arr = arr;
    for (auto it = const_arr.iterator(); it.hasNext(); it.next()) {
        forward_res.push_back(it.get());
    }
    ASSERT_EQ(forward_res.size(), 3);
    EXPECT_EQ(forward_res[0], 15);
    EXPECT_EQ(forward_res[1], 25);
    EXPECT_EQ(forward_res[2], 35); 

    std::vector<int> reverse_res;
    for (auto it = const_arr.reverseIterator(); it.hasNext(); it.next()) {
        reverse_res.push_back(it.get());
    }
    ASSERT_EQ(reverse_res.size(), 3);
    EXPECT_EQ(reverse_res[0], 35);
    EXPECT_EQ(reverse_res[1], 25);
    EXPECT_EQ(reverse_res[2], 15);
}