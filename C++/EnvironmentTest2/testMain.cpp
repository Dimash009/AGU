#include <iostream>
#include <vector>
#include <functional>
#include <cmath>
#include <stdexcept>

#include "../src/MassConverter.h"

class CFixture
{
public:
    void AddTest(std::function<int()> test)
    {
        m_tests.emplace_back(std::move(test));
    }

    void Run()
    {
        std::cout << "Running " << m_tests.size() << " tests..." << std::endl;

        for (size_t i = 0; i < m_tests.size(); ++i)
        {
            try
            {
                const auto result = m_tests[i]();
                if (result == 0)
                {
                    m_passed++;
                    std::cout << "[PASS] Test " << (i + 1) << std::endl;
                }
                else
                {
                    m_failed++;
                    std::cout << "[FAIL] Test " << (i + 1) << ": " << result << std::endl;
                }
            }
            catch (const std::exception& e)
            {
                m_failed++;
                std::cout << "[FAIL] Test " << (i + 1) << ": " << e.what() << std::endl;
            }
        }

        std::cout << "Results: " << m_passed << " passed, " << m_failed << " failed\n";
    }

private:
    std::vector<std::function<int()>> m_tests;
    int m_passed = 0;
    int m_failed = 0;
};

static bool NearlyEqual(double a, double b, double eps = 1e-9)
{
    return std::fabs(a - b) < eps;
}

int TestMilligramToGram()
{
    // 1500 mg = 1.5 g
    return NearlyEqual(NMassConverter::Convert(1500.0, NMassConverter::EMassConversionType::MilligramToGram), 1.5) ? 0 : 1;
}

int TestGramToKilogram()
{
    // 2500 g = 2.5 kg
    return NearlyEqual(NMassConverter::Convert(2500.0, NMassConverter::EMassConversionType::GramToKilogram), 2.5) ? 0 : 1;
}

int TestKilogramToTon()
{
    // 3000 kg = 3 t
    return NearlyEqual(NMassConverter::Convert(3000.0, NMassConverter::EMassConversionType::KilogramToTon), 3.0) ? 0 : 1;
}

int TestTonToKilogram()
{
    // 2.5 t = 2500 kg
    return NearlyEqual(NMassConverter::Convert(2.5, NMassConverter::EMassConversionType::TonToKilogram), 2500.0) ? 0 : 1;
}

int TestPoundToKilogram()
{
    // 10 lb = 4.5359237 kg
    return NearlyEqual(NMassConverter::Convert(10.0, NMassConverter::EMassConversionType::PoundToKilogram), 4.5359237) ? 0 : 1;
}

int TestNegativeInput()
{
    try
    {
        NMassConverter::Convert(-1.0, NMassConverter::EMassConversionType::GramToKilogram);
    }
    catch (const std::invalid_argument&)
    {
        return 0;
    }
    return 1;
}

int TestUnsupportedConversionType()
{
    try
    {
        NMassConverter::Convert(12.0, NMassConverter::EMassConversionType::UnsupportedConversion);
    }
    catch (const std::invalid_argument&)
    {
        return 0;
    }
    return 1;
}

int TestZeroValue()
{
    // 0 should convert to 0 for all supported types
    if (!NearlyEqual(NMassConverter::Convert(0.0, NMassConverter::EMassConversionType::MilligramToGram), 0.0)) return 1;
    if (!NearlyEqual(NMassConverter::Convert(0.0, NMassConverter::EMassConversionType::GramToKilogram), 0.0)) return 1;
    if (!NearlyEqual(NMassConverter::Convert(0.0, NMassConverter::EMassConversionType::KilogramToTon), 0.0)) return 1;
    if (!NearlyEqual(NMassConverter::Convert(0.0, NMassConverter::EMassConversionType::TonToKilogram), 0.0)) return 1;
    if (!NearlyEqual(NMassConverter::Convert(0.0, NMassConverter::EMassConversionType::PoundToKilogram), 0.0)) return 1;
    return 0;
}

int main()
{
    CFixture f;

    f.AddTest(TestMilligramToGram);
    f.AddTest(TestGramToKilogram);
    f.AddTest(TestKilogramToTon);
    f.AddTest(TestTonToKilogram);
    f.AddTest(TestPoundToKilogram);
    f.AddTest(TestNegativeInput);
    f.AddTest(TestUnsupportedConversionType);
    f.AddTest(TestZeroValue);

    f.Run();

    return 0;
}