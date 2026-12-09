#include "test_utils.h"


// ТЕСТЫ КОНСТРУКТОРОВ
// Базовая проверка
TEST_F(ArrayTest, DefaultConstructor) {
    Array<int> arr;

    EXPECT_EQ(arr.size(), 0);
}

// Выделили на 100, но реальных элементов 0
TEST_F(ArrayTest, ConstructorWithCapacity) {
    Array<int> arr(100);

    EXPECT_EQ(arr.size(), 0);
}


// Выделяем на 0
TEST_F(ArrayTest, ZeroCapacityConstructor) {
    Array<int> arr(0);

    EXPECT_EQ(arr.size(), 0);
}

// Проверяем на Spy. Внутри массива пусто, поэтому конструкторы Spy не вызывались
TEST_F(ArrayTest, ConstructorWithCustomType) {
    Array<Spy> arr(10);

    EXPECT_EQ(arr.size(), 0);
    EXPECT_EQ(Spy::default_ctor_count, 0);
}

