#include "test_utils.h"





// Пустой массив
TEST_F(ArrayTest, CopyConstructorEmpty) {
    Array<Spy> a;
    Spy::reset();

    Array<Spy> b = a;

    EXPECT_EQ(b.size(), 0);

    EXPECT_EQ(Spy::copy_ctor_count, 0);
    EXPECT_EQ(Spy::move_ctor_count, 0);
}

// Вызов конструктора копирования, тот должен создать копии каждого элемента
TEST_F(ArrayTest, CopyConstructorWithElements) {
    Array<Spy> a;
    a.insert(Spy(10));
    a.insert(Spy(20));
    a.insert(Spy(30));

    Spy::reset();

    Array<Spy> b = a; 

    EXPECT_EQ(b.size(), 3);


    EXPECT_EQ(Spy::copy_ctor_count, 3);
    EXPECT_EQ(Spy::move_ctor_count, 0);


    EXPECT_EQ(b[0].id, 10);
    EXPECT_EQ(b[1].id, 20);
    EXPECT_EQ(b[2].id, 30);
}


// Глубокое копирование String
TEST_F(ArrayTest, CopyConstructorDeepCopy) {
    
    Array<std::string> a;
    a.insert("Apple");
    a.insert("Banana");

    Array<std::string> b = a;

    b[0] = "Cherry";

    EXPECT_EQ(a[0], "Apple");
    EXPECT_EQ(b[0], "Cherry");
}




TEST_F(ArrayTest, CopyAssignmentEmptyToNonEmpty) {
    Array<Spy> a; 

    Array<Spy> b;
    b.insert(Spy(1));
    b.insert(Spy(2));

    Spy::reset();

    b = a;

    EXPECT_EQ(b.size(), 0);

    EXPECT_EQ(Spy::copy_ctor_count, 0);
    EXPECT_EQ(Spy::dtor_count, 2);
}

TEST_F(ArrayTest, CopyAssignmentNonEmpty) {
    Array<Spy> a;
    a.insert(Spy(10));
    a.insert(Spy(20));

    Array<Spy> b;
    b.insert(Spy(99));

    Spy::reset();

    b = a;

    EXPECT_EQ(b.size(), 2);


    EXPECT_EQ(Spy::copy_ctor_count, 2);
    EXPECT_EQ(Spy::dtor_count, 1);
    EXPECT_EQ(Spy::move_ctor_count, 0);

    EXPECT_EQ(b[0].id, 10);
    EXPECT_EQ(b[1].id, 20);
}

TEST_F(ArrayTest, CopyAssignmentSelf) {
    Array<Spy> a;
    a.insert(Spy(42));

    Spy::reset();

    a = a;


    EXPECT_EQ(a.size(), 1);
    EXPECT_EQ(Spy::copy_ctor_count, 0); 
    EXPECT_EQ(Spy::dtor_count, 0);  
}

TEST_F(ArrayTest, CopyAssignmentDeepCopy) {
    Array<std::string> a;
    a.insert("String 1");

    Array<std::string> b;
    b.insert("Never gonna give you up Never gonna let you down Never gonna run around an desert you");

    b = a; 

    EXPECT_EQ(b.size(), 1);
    EXPECT_EQ(b[0], "String 1");

    b[0] = "String 2";
    EXPECT_EQ(a[0], "String 1");
}