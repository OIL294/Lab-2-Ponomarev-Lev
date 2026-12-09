#include "test_utils.h"



// ТЕСТЫ ДЕСТРУКТОРОВ
// Базовый деструктор
TEST_F(ArrayTest, DestructorEmptyArray) {
    {
        Array<Spy> arr;
        EXPECT_EQ(arr.size(), 0);
    }

    EXPECT_EQ(Spy::dtor_count, 0);
}

// Проверяем деструкторы массива
TEST_F(ArrayTest, DestructorCallsElementDestructors) {
    {
        Array<Spy> arr;
        arr.insert(Spy(1));
        arr.insert(Spy(2));

        Spy::reset();

        EXPECT_EQ(arr.size(), 2);
    }

    EXPECT_EQ(Spy::dtor_count, 2);
}

// Деструкторы после удаления
TEST_F(ArrayTest, DestructorAfterRemove) {
    {
        Array<Spy> arr;
        arr.insert(Spy(1));
        arr.insert(Spy(2));
        arr.insert(Spy(3));

        arr.remove(1);

        Spy::reset();

        EXPECT_EQ(arr.size(), 2);
    }

    EXPECT_EQ(Spy::dtor_count, 2);
}

// Создаем и удаляем много массивов подряд
TEST_F(ArrayTest, DestructorStressNoDoubleFree) {
    for (int i = 0; i < 100; ++i) {
        Array<int> arr(10);
        arr.insert(i);
    }
    SUCCEED();
}

// Проверка на стрингах
TEST_F(ArrayTest, DestructorWithStrings) {
    {
        Array<std::string> arr;
        arr.insert("String 1");
        arr.insert("String 2 ");
        arr.insert("Never gonna give you up Never gonna let you down Never gonna run around an desert you");

        EXPECT_EQ(arr.size(), 3);
    }

    SUCCEED();
}