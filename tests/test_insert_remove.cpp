#include "test_utils.h"


// Вставка в пустой массив
TEST_F(ArrayTest, InsertToEmpty) {
    Array<Spy> arr;

    int idx = arr.insert(Spy(10));

    EXPECT_EQ(idx, 0); 
    EXPECT_EQ(arr.size(), 1);

    EXPECT_EQ(arr[0].id, 10);
}


// Вставка в массив с предельной емкостью
TEST_F(ArrayTest, InsertTriggersGrowAndUsesMove) {

    Array<Spy> arr(2);
    arr.insert(Spy(1));
    arr.insert(Spy(2));

    Spy::reset();

    arr.insert(Spy(3));

    EXPECT_EQ(arr.size(), 3);

    EXPECT_EQ(Spy::move_ctor_count, 2);
    EXPECT_EQ(Spy::copy_ctor_count, 1);

    EXPECT_EQ(Spy::dtor_count, 3);
}

TEST_F(ArrayTest, InsertStringsEnd) {
    Array<std::string> arr;
    arr.insert("Hello");
    arr.insert("World");

    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0], "Hello");
    EXPECT_EQ(arr[1], "World");
}


// Вставка в начало по индексу
TEST_F(ArrayTest, InsertAtIndexStart) {
    Array<Spy> arr;
    arr.insert(Spy(2));
    arr.insert(Spy(3));

    Spy::reset();


    int idx = arr.insert(0, Spy(1));

    EXPECT_EQ(idx, 0);
    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0].id, 1);
    EXPECT_EQ(arr[1].id, 2);
    EXPECT_EQ(arr[2].id, 3);


    EXPECT_EQ(Spy::move_ctor_count, 2);

    EXPECT_EQ(Spy::copy_ctor_count, 1);
}

// Вставка в середину (в конец)
TEST_F(ArrayTest, InsertAtIndexMiddle) {
    Array<Spy> arr;
    arr.insert(Spy(10));
    arr.insert(Spy(30));

    Spy::reset();

    arr.insert(1, Spy(20));

    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0].id, 10);
    EXPECT_EQ(arr[1].id, 20);
    EXPECT_EQ(arr[2].id, 30);


    EXPECT_EQ(Spy::move_ctor_count, 1);
    EXPECT_EQ(Spy::copy_ctor_count, 1);
}

// Вставка строки в середину
TEST_F(ArrayTest, InsertStringsMiddle) {
    Array<std::string> arr;
    arr.insert("Apple");
    arr.insert("Cherry");

    arr.insert(1, "Banana"); 

    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0], "Apple");
    EXPECT_EQ(arr[1], "Banana");
    EXPECT_EQ(arr[2], "Cherry");
}



// Удаление из середины
TEST_F(ArrayTest, RemoveFromMiddle) {
    Array<Spy> arr;
    arr.insert(Spy(1));
    arr.insert(Spy(2));
    arr.insert(Spy(3));

    Spy::reset();

    arr.remove(1);

    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0].id, 1);
    EXPECT_EQ(arr[1].id, 3);

    EXPECT_EQ(Spy::dtor_count, 2);
    EXPECT_EQ(Spy::move_ctor_count, 1);

    EXPECT_EQ(Spy::copy_ctor_count, 0);
}

// Удаление с начала
TEST_F(ArrayTest, RemoveFromStart) {
    Array<Spy> arr;
    arr.insert(Spy(1));
    arr.insert(Spy(2));

    Spy::reset();

    arr.remove(0);

    EXPECT_EQ(arr.size(), 1);
    EXPECT_EQ(arr[0].id, 2);

    EXPECT_EQ(Spy::move_ctor_count, 1);
}

// Удаление с конца
TEST_F(ArrayTest, RemoveFromEnd) {
    Array<Spy> arr;
    arr.insert(Spy(1));
    arr.insert(Spy(2));

    Spy::reset();

    arr.remove(1);

    EXPECT_EQ(arr.size(), 1);
    EXPECT_EQ(arr[0].id, 1);


    EXPECT_EQ(Spy::dtor_count, 1);
    EXPECT_EQ(Spy::move_ctor_count, 0);
}

// Удаление единственного элемента
TEST_F(ArrayTest, RemoveOnlyElement) {
    Array<Spy> arr;
    arr.insert(Spy(1));

    Spy::reset();

    arr.remove(0);

    EXPECT_EQ(arr.size(), 0);

    EXPECT_EQ(Spy::dtor_count, 1);
    EXPECT_EQ(Spy::move_ctor_count, 0);
}

// Удаление строк
TEST_F(ArrayTest, RemoveStrings) {
    Array<std::string> arr;
    arr.insert("Apple");
    arr.insert("Banana");
    arr.insert("Cherry");

    arr.remove(0);

    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0], "Banana");
    EXPECT_EQ(arr[1], "Cherry");
}