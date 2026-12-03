#include <iostream>
#include <string>

#include "MassConverter.h"

std::ostream& operator<<(std::ostream& os, NMassConverter::EMassConversionType ct)
{
    switch (ct)
    {
        case NMassConverter::EMassConversionType::MilligramToGram:
            return os << "MilligramToGram";
        case NMassConverter::EMassConversionType::GramToKilogram:
            return os << "GramToKilogram";
        case NMassConverter::EMassConversionType::KilogramToTon:
            return os << "KilogramToTon";
        case NMassConverter::EMassConversionType::TonToKilogram:
            return os << "TonToKilogram";
        case NMassConverter::EMassConversionType::PoundToKilogram:
            return os << "PoundToKilogram";
        default:
            return os << "Unknown conversion type";
    }
}

int main(int argc, char* argv[])
{
    // Теперь достаточно 4 аргументов (плюс имя программы = 5)
    if (argc != 5)
    {
        std::cerr << "Usage: --in <input> --ct <conversion_type>" << std::endl;
        std::cerr << "Conversion types: 0=MilligramToGram, 1=GramToKilogram, 2=KilogramToTon, 3=TonToKilogram, 4=PoundToKilogram" << std::endl;
        return 1;
    }
    
    double input_value = 0.0;
    int conversion_type = -1;
    
    // Разбор аргументов командной строки
    for (int i = 1; i < argc; i += 2)
    {
        if (i + 1 >= argc)
        {
            std::cerr << "Error: Missing value for argument " << argv[i] << std::endl;
            return 1;
        }
        
        std::string arg = argv[i];
        std::string value = argv[i + 1];
        
        if (arg == "--in")
        {
            try
            {
                input_value = std::stod(value);
            }
            catch (const std::exception&)
            {
                std::cerr << "Error: Invalid input value '" << value << "'. Must be a number." << std::endl;
                return 1;
            }
        }
        else if (arg == "--ct")
        {
            try
            {
                conversion_type = std::stoi(value);
                // Проверяем, что тип от 0 до 4 включительно
                if (conversion_type < 0 || conversion_type > 4)
                {
                    std::cerr << "Error: Invalid conversion type '" << value << "'. Must be 0, 1, 2, 3, or 4." << std::endl;
                    return 1;
                }
            }
            catch (const std::exception& e)
            {
                std::cerr << "Error: Invalid conversion type '" << value << "'. Must be a number." << std::endl;
                return 1;
            }
        }
        else
        {
            std::cerr << "Error: Unknown argument '" << arg << "'" << std::endl;
            return 1;
        }
    }
    
    // Приводим int к типу enum и вызываем конвертацию
    auto ct = static_cast<NMassConverter::EMassConversionType>(conversion_type);
    std::cout << input_value << " " << ct << " equals " << NMassConverter::Convert(input_value, ct) << std::endl;

    return 0;
}