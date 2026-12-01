#include <iostream>
#include <fstream>
#include <map>
#include <string>


int main()
{
    std::fstream file("input.txt");
    std::string readNum;
    std::map<int, int> nums;
    std::multimap<int, int,std::greater<int>> sortedNums;

    if(file.is_open())
    {
        while(getline(file, readNum))
        {
            int num = std::stoi(readNum);
            nums[num]++;
        }
        for(const auto& [k,v] : nums)
        {
            sortedNums.insert({v,k});
        }
        long long res = 1;
        long long res2 = 1;
        int counter = 0;
        for(const auto& i : sortedNums)
        {
            if(counter == 3) break;
            res *= i.second;
            counter++;
        }
        counter = 0;
        for(const auto& i = sortedNums.rbegin(); i != sortedNums.rend(); ++i)
        {
            if(counter == 3) break;
            res2 *= i->second;
            counter++;
        }
        
        std::cout << res << std::endl;
        std::cout << res2 << std::endl;
        file.close();
    }


    
    return 0;
}