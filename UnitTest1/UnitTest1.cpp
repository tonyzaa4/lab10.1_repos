#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_10.1+/Student.h"
#include "../Lab_10.1+/Task.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(Test_GetAverageGrade_Calculation)
		{
			// Arrange (Підготовка даних)
			Student s;
			s.specializacia = KN; // Комп'ютерні науки
			s.physics = 5;
			s.math = 4;
			s.program = 3;
			// Логіка: (5 + 4 + 3) / 3 = 12 / 3 = 4.0

			double expected = 4.0;

			// Act (Дія)
			double actual = GetAverageGrade(s);

			// Assert (Перевірка)
			// Третій параметр 0.0001 - це допустима похибка (delta) для double
			Assert::AreEqual(expected, actual, 0.0001, L"Середній бал пораховано неправильно!");
		}
	};
}
