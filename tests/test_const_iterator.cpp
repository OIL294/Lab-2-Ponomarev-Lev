#include "test_utils.h"


// Константный пустой массив
TEST_F(ArrayTest, ConstIteratorEmptyArray) {
    const Array<int> arr;
    auto it = arr.iterator();

    EXPECT_FALSE(it.hasNext());
}

// Один элемент
TEST_F(ArrayTest, ConstIteratorSingleElement) {
    Array<int> temp;
    temp.insert(42);
    const Array<int>& arr = temp;

    auto it = arr.iterator();

    EXPECT_FALSE(it.hasNext());
    EXPECT_EQ(it.get(), 42);
    EXPECT_EQ(*it, 42);
}


//Константный вперед
TEST_F(ArrayTest, ConstIteratorForwardTraversal) {
    Array<int> temp;
    temp.insert(10);
    temp.insert(20);
    temp.insert(30);
    const Array<int>& arr = temp;

    auto it = arr.iterator();

    EXPECT_EQ(it.get(), 10);
    ++it;
    EXPECT_EQ(it.get(), 20);
    it++;
    EXPECT_EQ(it.get(), 30);
}

// Константный назад
TEST_F(ArrayTest, ConstReverseIteratorTraversal) {
    Array<int> temp;
    temp.insert(10);
    temp.insert(20);
    temp.insert(30);
    const Array<int>& arr = temp;

    auto it = arr.reverseIterator();

    EXPECT_EQ(*it, 30);
    ++it;
    EXPECT_EQ(*it, 20);
    ++it;
    EXPECT_EQ(*it, 10);
}

// Проверка операторов == и !=
TEST_F(ArrayTest, ConstIteratorComparison) {
    Array<int> temp;
    temp.insert(1);
    temp.insert(2);
    const Array<int>& arr = temp;

    auto it1 = arr.begin();
    auto it2 = arr.begin();
    auto it3 = arr.end();


    EXPECT_TRUE(it1 == it2);
    EXPECT_FALSE(it1 != it2);

    EXPECT_TRUE(it1 != it3);
    EXPECT_FALSE(it1 == it3);
}


// Вызов cbegin() и cend()
TEST_F(ArrayTest, ConstIteratorCbeginCend) {
    Array<int> temp;
    temp.insert(5);
    temp.insert(6);
    const Array<int>& arr = temp;

    
    auto it = arr.cbegin();
    auto end = arr.cend();

    EXPECT_TRUE(it != end);
    EXPECT_EQ(*it, 5);

    ++it;
    EXPECT_EQ(*it, 6);

    ++it;
    EXPECT_TRUE(it == end);
}

