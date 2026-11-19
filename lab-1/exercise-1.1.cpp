#include <iostream>
#include <stdexcept>
#include <string>

int main()
{
    std::string s = "01234";
    try
    {
        for (unsigned i = s.size() - 1; i >= 0; i--)
        {
            std::cout << s.at(i) << std::endl;
        }
    }
    catch (const std::out_of_range &)
    {
        std::cout << "Index out of range" << std::endl;
        return 1;
    }

    return 0;
}
