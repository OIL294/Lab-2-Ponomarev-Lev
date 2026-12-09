#include "test_utils.h"


// Проверка RangeFor с чтением
TEST_F(ArrayTest, RangeForRead) {
    Array<int> arr;
    arr.insert(1);
    arr.insert(2);
    arr.insert(3);

    int sum = 0;

    for (int x : arr) {
        sum += x;
        x *= 10;
    }
    EXPECT_EQ(sum, 6);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
}

// RangeFor с изменением
TEST_F(ArrayTest, RangeForModify) {
    Array<int> arr;
    arr.insert(1);
    arr.insert(2);
    arr.insert(3);

    for (int& x : arr) {
        x *= 10;
    }

    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
    EXPECT_EQ(arr[2], 30);
}

// RangeFor на стрингах
TEST_F(ArrayTest, RangeForStrings) {
    Array<std::string> arr;
    arr.insert("Never gonna give you up ");
    arr.insert("Never gonna let you down");

    std::string result = "";
    for (const auto& s : arr) {
        result += s;
    }
    EXPECT_EQ(result, "Never gonna give you up Never gonna let you down");
}


// range for на константном итераторе
TEST_F(ArrayTest, ConstIteratorRangeFor) {
    Array<std::string> temp;
    temp.insert("Hello");
    temp.insert("Const");
    temp.insert("World");
    const Array<std::string>& arr = temp;

    std::string result = "";

    for (const auto& s : arr) {
        result += s + " ";
    }

    EXPECT_EQ(result, "Hello Const World ");
}


// begin end в пустом массиве
TEST_F(ArrayTest, BeginEndEmptyArray) {
    Array<int> arr;

    auto it_begin = arr.begin();
    auto it_end = arr.end();

    EXPECT_TRUE(it_begin == it_end);
}

// проверка begin end в непустом массиве
TEST_F(ArrayTest, BeginEndNonEmptyArray) {
    Array<int> arr;
    arr.insert(10);
    arr.insert(20);

    auto it_begin = arr.begin();
    auto it_end = arr.end();

    EXPECT_EQ(*it_begin, 10);

    EXPECT_FALSE(it_begin == it_end);

    ++it_begin;
    EXPECT_FALSE(it_begin == it_end);

    ++it_begin;
    EXPECT_TRUE(it_begin == it_end);
}

// проверка begin const и end const
TEST_F(ArrayTest, ConstBeginEnd) {
    Array<int> temp;
    temp.insert(5);
    const Array<int>& arr = temp;

    auto it_begin = arr.begin();
    auto it_end = arr.end();

    EXPECT_EQ(*it_begin, 5);
    EXPECT_FALSE(it_begin == it_end);
}

// проверка cbegin cend
TEST_F(ArrayTest, CbeginCend) {
    Array<int> arr;
    arr.insert(7);
    arr.insert(8);

    auto it_begin = arr.cbegin();
    auto it_end = arr.cend();

    EXPECT_EQ(*it_begin, 7);
    EXPECT_FALSE(it_begin == it_end);

    EXPECT_TRUE(it_begin == arr.begin());
}


// цикл на пустом массиве
TEST_F(ArrayTest, RangeForEmptyArray) {
    Array<int> arr;

    int count = 0;

    for (int x : arr) {
        (void)x;
        count++;
    }

    EXPECT_EQ(count, 0);
}

TEST_F(ArrayTest, RangeForConstArray) {
    Array<std::string> temp;
    temp.insert("Never gonna give you up ");
    temp.insert("Never gonna let you down");
    const Array<std::string>& arr = temp;

    std::string result = "";

    for (const auto& s : arr) {
        result += s;
    }

    EXPECT_EQ(result, "Never gonna give you up Never gonna let you down");
}