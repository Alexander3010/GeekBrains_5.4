// deepCopies.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <algorithm>
#include <vector>
#include <array>
#include <unordered_map>

// демонстрация глубокого копирования unordered map 
void DeepCopyMap()
{
    std::unordered_map<unsigned, std::shared_ptr<std::string>> startMap;
    startMap[1] = std::make_shared<std::string>("1 Base value");
    startMap[2] = std::make_shared<std::string>("2 Base value");
    startMap[3] = std::make_shared<std::string>("3 Base value");

    std::cout << "\nBase map: " << std::endl;
    std::for_each(startMap.begin(), startMap.end(), [](const auto& str) {
        std::cout << *str.second << std::endl;
        });

    std::unordered_map<unsigned, std::shared_ptr<std::string>> copyMap;
    copyMap[1] = std::make_shared<std::string>("55 value of the second map");
    copyMap[2] = std::make_shared<std::string>("99 value of the second map");

    std::cout << "\nThe second map: " << std::endl;
    std::for_each(copyMap.begin(), copyMap.end(), [](const auto& str) {
        std::cout << *str.second << std::endl;
        });

    //глубокое копирование
    for (const auto& el : startMap) {
        copyMap[el.first] = std::make_shared<std::string>(*el.second);
    }

    std::cout << "\n\nCopy base map into the second\nBase map after copying:\n";
    std::for_each(startMap.begin(), startMap.end(), [](const auto& str) {
        std::cout << *str.second << std::endl;
        });

    std::cout << "\n\nThe second map after copying:\n";
    std::for_each(copyMap.begin(), copyMap.end(), [](const auto& str) {
        std::cout << *str.second << std::endl;
        });
}

// класс глубокое копирования для вектора 
class DeepCopy {
public:
    int* data;
    DeepCopy(int value) {
        data = new int(value);
    }
    // Конструктор глубокого копирования  
    DeepCopy(const DeepCopy& other){
        data = new int(*other.data);  // Выделяет новую память для копии  
    }
};

void print(std::vector<DeepCopy> *vectorToPrint, std::string Message) {
    std::cout << Message << std::endl;

    std::for_each(vectorToPrint->begin(), vectorToPrint->end(), [](const DeepCopy& value) {
        std::cout << *value.data << " , "; 
        });

    std::cout << "\n\n";
}

int main()
{
    std::cout << "Deep copy vectors :" << std::endl;
    std::vector<DeepCopy> vectorBase{ DeepCopy(1), DeepCopy(2), DeepCopy(3) };
    print(&vectorBase, "Base vector:");

    std::fill(vectorBase.begin(), vectorBase.end(), DeepCopy(9));
    print(&vectorBase, "Fill base vector with 9:");

    std::vector<DeepCopy> vectorCopy{ DeepCopy(0), DeepCopy(0), DeepCopy(0) };
    print(&vectorCopy, "The second vector:");

    std::copy(vectorBase.begin(), vectorBase.end(), vectorCopy.begin());

    print(&vectorBase, "Copy base vector into the second vector\nBase vector:");
    print(&vectorCopy,"The second vector:");

    std::cout << "\n\nDeep copy unordered map :" << std::endl;
    DeepCopyMap();
}

