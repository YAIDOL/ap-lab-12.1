#include "CppUnitTest.h"
#include <sstream>
#include "../Lab121/Lab121.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(UnitTest121)
{
public:
    TEST_METHOD(CheckResult)
    {
        stringstream file;
        for (int x : {-7, -3, 0, -8, 4})
            file.write((char*)&x, sizeof(x));
        int a, b;
        Assert::IsTrue(Find(file, a, b));
        Assert::AreEqual(-3, a);
        Assert::AreEqual(-8, b);
        stringstream empty;
        Assert::IsFalse(Find(empty, a, b));
    }
};
