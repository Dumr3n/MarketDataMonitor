#include <iostream>
#include <string_view>

int main()
{
    std::string_view appName{{"Market Data Monitor"}};
    std::cout << appName << std::endl;
    return 0;
}