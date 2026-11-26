#include <iostream>
#include <string>
#include <vector>

void find_words(
    const std::vector<std::string>& grid,
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
)
{
    solution.clear();
    not_found.clear();

    // Create solution grid full of '#'
    for (int r = 0; r < grid.size(); r++) {
        solution.push_back(std::string(grid[r].size(), '#'));
    }

    // Check every word
    for (int w = 0; w < words.size(); w++) {

        std::string word = words[w];
        bool found = false;

        // SEARCH HORIZONTALLY

        for (int row = 0; row < grid.size(); row++) {

            if (word.size() <= grid[row].size()) {

                for (int start = 0;
                     start <= (int)grid[row].size() - (int)word.size();
                     start++) {

                    bool match = true;

                    for (int i = 0; i < word.size(); i++) {

                        if (grid[row][start + i] != word[i]) {
                            match = false;
                        }
                    }

                    if (match) {

                        found = true;

                        for (int i = 0; i < word.size(); i++) {
                            solution[row][start + i] = word[i];
                        }
                    }
                }
            }
        }

        // SEARCH VERTICALLY

        if (word.size() <= grid.size()) {

            for (int col = 0; col < grid[0].size(); col++) {

                for (int start = 0;
                     start <= (int)grid.size() - (int)word.size();
                     start++) {

                    bool match = true;

                    for (int i = 0; i < word.size(); i++) {

                        if (grid[start + i][col] != word[i]) {
                            match = false;
                        }
                    }

                    if (match) {

                        found = true;

                        for (int i = 0; i < word.size(); i++) {
                            solution[start + i][col] = word[i];
                        }
                    }
                }
            }
        }

        if (found == false) {
            not_found.push_back(word);
        }
    }
}

int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}

