#pragma once
#include <gtest/gtest.h>
#include "Array.h"

class Spy {
public:
    inline static int default_ctor_count = 0;
    inline static int copy_ctor_count = 0;
    inline static int move_ctor_count = 0;
    inline static int copy_assign_count = 0;
    inline static int move_assign_count = 0;
    inline static int dtor_count = 0;

    int id; // Идентификатор класса

    // Конструктор по умолчанию
    Spy(int id = 0) : id(id) {
        ++default_ctor_count;
    }

    // Конструктор копирования
    Spy(const Spy& other) : id(other.id) {
        ++copy_ctor_count;
    }

    // Конструктор перемещения
    Spy(Spy&& other) noexcept : id(other.id) {
        ++move_ctor_count;
        other.id = -1;
    }

    // Оператор копирующего присваивания
    Spy& operator=(const Spy& other) {
        if (this != &other) { // Проверяем, что это два разных класса
            id = other.id;
            ++copy_assign_count;
        }
        return *this;
    }

    // Оператор перемещающего присваивания
    Spy& operator=(Spy&& other) noexcept {
        if (this != &other) { // Проверяем, что это два разных класса
            id = other.id;
            other.id = -1; // Помечаем разграбленным
            ++move_assign_count;
        }
        return *this;
    }

    // Деструктор
    ~Spy() {
        ++dtor_count;
    }

    // Сброс счетчиков
    static void reset() {
        default_ctor_count = 0;
        copy_ctor_count = 0;
        move_ctor_count = 0;
        copy_assign_count = 0;
        move_assign_count = 0;
        dtor_count = 0;
    }
};


class ArrayTest : public ::testing::Test {
protected:

    void SetUp() override {
        Spy::reset();
    }
};