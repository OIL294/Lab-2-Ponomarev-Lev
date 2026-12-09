#include "test_utils.h"


// Пустое перемещение
TEST_F(ArrayTest, MoveConstructorEmpty) {
    Array<Spy> a;
    Spy::reset();

    Array<Spy> b = std::move(a);

    EXPECT_EQ(b.size(), 0);
    EXPECT_EQ(a.size(), 0);
    
    EXPECT_EQ(Spy::copy_ctor_count, 0);
    EXPECT_EQ(Spy::move_ctor_count, 0);
}

// Базовое перемещение
TEST_F(ArrayTest, MoveConstructorWithElements) {
    Array<Spy> a;
    a.insert(Spy(10));
    a.insert(Spy(20));
    a.insert(Spy(30));

    Spy::reset();

    Array<Spy> b = std::move(a);

    
    EXPECT_EQ(b.size(), 3);
    EXPECT_EQ(b[0].id, 10);
    EXPECT_EQ(b[1].id, 20);
    EXPECT_EQ(b[2].id, 30);

    EXPECT_EQ(a.size(), 0);

    EXPECT_EQ(Spy::copy_ctor_count, 0);
    EXPECT_EQ(Spy::move_ctor_count, 0);
}

// Перемещение с глубоким копированием строк
TEST_F(ArrayTest, MoveConstructorDeepCopyStrings) {
    Array<std::string> a;
    a.insert("Never gonna give you up Never gonna let you down Never gonna run around an desert you");
    a.insert("We're no strangers to love You know the rules and so do I A full commitment's what I'm thinkin' of You wouldn't get this from any other guy");

    Array<std::string> b = std::move(a);

    EXPECT_EQ(b.size(), 2);
    EXPECT_EQ(b[0], "Never gonna give you up Never gonna let you down Never gonna run around an desert you");

    EXPECT_EQ(a.size(), 0);
}


// Перемещение в пустоту
TEST_F(ArrayTest, MoveAssignmentToEmpty) {
    Array<Spy> a;
    a.insert(Spy(42));

    Array<Spy> b;

    Spy::reset();

    b = std::move(a);

    EXPECT_EQ(b.size(), 1);
    EXPECT_EQ(b[0].id, 42);
    EXPECT_EQ(a.size(), 0);

    EXPECT_EQ(Spy::copy_ctor_count, 0);
    EXPECT_EQ(Spy::move_ctor_count, 0);

    EXPECT_EQ(Spy::dtor_count, 0);
}

// Перемещение в имеющиеся данные
TEST_F(ArrayTest, MoveAssignmentToPopulated) {
    Array<Spy> a;
    a.insert(Spy(10));
    a.insert(Spy(20));

    Array<Spy> b;
    b.insert(Spy(99));

    Spy::reset();

    b = std::move(a); 

    EXPECT_EQ(b.size(), 2);
    EXPECT_EQ(b[0].id, 10);
    EXPECT_EQ(b[1].id, 20);


    EXPECT_EQ(a.size(), 0);

    EXPECT_EQ(Spy::dtor_count, 1);

    EXPECT_EQ(Spy::copy_ctor_count, 0);
    EXPECT_EQ(Spy::move_ctor_count, 0);
}

// Самоперемещение
TEST_F(ArrayTest, MoveAssignmentSelf) {
    Array<Spy> a;
    a.insert(Spy(7));

    Spy::reset();

    a = std::move(a);

    EXPECT_EQ(a.size(), 1);
    EXPECT_EQ(a[0].id, 7);
    EXPECT_EQ(Spy::dtor_count, 0);
    EXPECT_EQ(Spy::move_ctor_count, 0);
}

// Перемещение строк в уже имеющееся
TEST_F(ArrayTest, MoveAssignmentStrings) {
    Array<std::string> a;
    a.insert("Hello");

    Array<std::string> b;
    b.insert("World");

    b = std::move(a);

    EXPECT_EQ(b.size(), 1);
    EXPECT_EQ(b[0], "Hello");
    EXPECT_EQ(a.size(), 0);
}