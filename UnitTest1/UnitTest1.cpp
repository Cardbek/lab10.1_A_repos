#include "pch.h"
#include "CppUnitTest.h"
#include "../lab10.1 A/lab10.1A.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(TestCalculatePercentage)
        {
            const int count = 4;
            Student* students = new Student[count];

            students[0].gradePhysics = 5;
            students[0].gradeMath = 5;
            students[0].gradeCS = 5;

            students[1].gradePhysics = 4;
            students[1].gradeMath = 4;
            students[1].gradeCS = 4;

            students[2].gradePhysics = 3;
            students[2].gradeMath = 5;
            students[2].gradeCS = 5;

            students[3].gradePhysics = 2;
            students[3].gradeMath = 5;
            students[3].gradeCS = 5;

            double expected = 50.0;

            double actual = calculatePercentageNoThrees(students, count);

           
            Assert::AreEqual(expected, actual, 0.001);

            delete[] students;
        }

        TEST_METHOD(TestEnumConversion)
        {
            int input = 0;
            Specialty expected = KN;

            Specialty actual = intToSpecialty(input);

            Assert::AreEqual((int)expected, (int)actual);
        }

        TEST_METHOD(TestEmptyArray)
        {
            Student* students = nullptr;
            int count = 0;

            double expected = 0.0;
            double actual = calculatePercentageNoThrees(students, count);

            Assert::AreEqual(expected, actual, 0.001);
        }
    };
}