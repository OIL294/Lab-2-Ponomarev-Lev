#include "test_utils.h"


// Проверка пустоты
TEST_F(ArrayTest, IteratorEmptyArray) {
    Array<int> arr;
    auto it = arr.iterator();

    EXPECT_FALSE(it.hasNext());
}

// Проверка есть ли следующий элемент когда 1 элемент
TEST_F(ArrayTest, IteratorSingleElement) {
    Array<int> arr;
    arr.insert(42);

    auto it = arr.iterator();

    EXPECT_FALSE(it.hasNext());
    EXPECT_EQ(it.get(), 42);
}

// Проверка итератора вперед
TEST_F(ArrayTest, IteratorForwardTraversal) {
    Array<int> arr;
    arr.insert(10);
    arr.insert(20);
    arr.insert(30);

    auto it = arr.iterator();

    EXPECT_EQ(it.get(), 10);
    it.next();
    EXPECT_EQ(it.get(), 20);
    it.next();
    EXPECT_EQ(it.get(), 30);
}

// Замена элемента через set
TEST_F(ArrayTest, IteratorSetMethod) {
    Array<int> arr;
    arr.insert(1);
    arr.insert(2);

    auto it = arr.iterator();
    it.set(100); 

    it.next();
    it.set(200);

    EXPECT_EQ(arr[0], 100);
    EXPECT_EQ(arr[1], 200);
}

// Проверка операторов
TEST_F(ArrayTest, IteratorOperators) {
    Array<int> arr;
    arr.insert(5);
    arr.insert(15);

    auto it = arr.iterator();

    EXPECT_EQ(*it, 5);

    ++it;
    EXPECT_EQ(*it, 15);

    *it = 99;
    EXPECT_EQ(arr[1], 99);

    auto it2 = arr.iterator();
    auto it_old = it2++;

    EXPECT_EQ(*it_old, 5);
    EXPECT_EQ(*it2, 99);
}

// Идем по реверсивному итератору
TEST_F(ArrayTest, ReverseIteratorTraversal) {
    Array<int> arr;
    arr.insert(10);
    arr.insert(20);
    arr.insert(30);

    auto it = arr.reverseIterator();


    EXPECT_TRUE(it.hasNext());
    EXPECT_EQ(it.get(), 30);

    it.next();
    EXPECT_EQ(it.get(), 20);

    it.next();
    EXPECT_EQ(it.get(), 10);
}

// Работа операторов в реверсивном итераторе
TEST_F(ArrayTest, ReverseIteratorOperators) {
    Array<int> arr;
    arr.insert(1);
    arr.insert(2);

    auto it = arr.reverseIterator();

    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 1);
}


// Проверка вызовется ли константный итератор
TEST_F(ArrayTest, ConstIteratorReadOnly) {
    Array<int> arr;
    arr.insert(7);
    arr.insert(8);

    const Array<int>& const_arr = arr;

    auto it = const_arr.iterator();

    EXPECT_EQ(it.get(), 7);
    

    ++it;
    EXPECT_EQ(*it, 8);
}

// Проверка вызовется ли константный реверсивный итератор
TEST_F(ArrayTest, ConstReverseIterator) {
    Array<int> arr;
    arr.insert(1);
    arr.insert(2);
    const Array<int>& const_arr = arr;

    auto it = const_arr.reverseIterator();

    EXPECT_EQ(*it, 2);

    //it.set(99); // Ошибка компиляции, нет метода set. Так и должно быть
    
    ++it;
    EXPECT_EQ(*it, 1);
}



// Проверка операторов == и !=
TEST_F(ArrayTest, IteratorComparison) {
    Array<int> arr;
    arr.insert(1);
    arr.insert(2);

    auto it1 = arr.begin();
    auto it2 = arr.begin();
    auto it3 = arr.end();


    EXPECT_TRUE(it1 == it2);
    EXPECT_FALSE(it1 != it2);

    EXPECT_TRUE(it1 != it3);
    EXPECT_FALSE(it1 == it3);
}


// Вызов begin() и end()
TEST_F(ArrayTest, IteratorBeginEnd) {
    Array<int> arr;
    arr.insert(5);
    arr.insert(6);


    auto it = arr.begin();
    auto end = arr.end();

    EXPECT_TRUE(it != end);
    EXPECT_EQ(*it, 5);

    ++it;
    EXPECT_EQ(*it, 6);

    ++it;
    EXPECT_TRUE(it == end);
}

