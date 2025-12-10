#include "pch.h"
#include "CppUnitTest.h"
#include "../lab12.3 A.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestMethod1)
		{
			string dataFile = "test_students.dat";
			string indexFile = "test_index.dat";

			//1. CREATE FILE
			{
				ofstream f(dataFile, ios::binary | ios::trunc);
				Student s1 = { "Brown", 2, KN, 90, 85, 88 };
				Student s2 = { "Adams", 1, IT, 75, 80, 70 };
				Student s3 = { "Clark", 2, IT, 60, 65, 55 };
				f.write((char*)&s1, sizeof(Student));
				f.write((char*)&s2, sizeof(Student));
				f.write((char*)&s3, sizeof(Student));
			}

			//2. SORT FILE
			sortFile(dataFile);

			// read back to check if sorted correctly
			Student a, b, c;
			{
				ifstream f(dataFile, ios::binary);
				f.read((char*)&a, sizeof(Student));
				f.read((char*)&b, sizeof(Student));
				f.read((char*)&c, sizeof(Student));
			}

			// expected sorted order:
			// 1) Adams (course 1)
			// 2) Brown (course 2)
			// 3) Clark (course 2)
			Assert::AreEqual(string("Adams"), string(a.surname));
			Assert::AreEqual(string("Brown"), string(b.surname));
			Assert::AreEqual(string("Clark"), string(c.surname));

			//3. BUILD INDEX
			buildIndex(dataFile, indexFile);

			//4. BINARY SEARCH TESTS
			bool found1 = binarySearch(dataFile, indexFile, "Brown", 2, KN);
			bool found2 = binarySearch(dataFile, indexFile, "Adams", 1, IT);
			bool found3 = binarySearch(dataFile, indexFile, "Unknown", 3, KN);

			Assert::IsTrue(found1);   // Brown must be found
			Assert::IsTrue(found2);   // Adams must be found
			Assert::IsFalse(found3);  // Unknown student must NOT be found
		}
	};
}