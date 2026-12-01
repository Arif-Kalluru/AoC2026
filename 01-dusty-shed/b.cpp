#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int read_nums(std::vector<int>& nums, std::unordered_map<int, int>& umap,
              const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening file\n";
        return -1;
    }

    int num;
    while (file >> num) {
        if (umap.find(num) == umap.end()) {
            nums.push_back(num);
        }
        umap[num]++;
    }

    return 0;
}

int main(int argc, char *argv[])
{
    std::unordered_map<int, int> freq;
    std::vector<int> nums;

    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <filename>\n";
        return -1;
    }

    if (read_nums(nums, freq, argv[1]))
        return -1;

    std::sort(nums.begin(), nums.end(), [&freq](int a, int b){
        return freq[a] < freq[b];
    });

    int result = 1;
    for (auto i = 1; i <= 3; i++) {
        result *= nums[i-1];
    }

    std::cout << result << "\n";
}