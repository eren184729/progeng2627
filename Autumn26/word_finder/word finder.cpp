#include <iostream>
#include <string>
#include <vector>




bool matches_horizontal(
    const std::vector<std::string>& grid,
    const std::string& word,
    int row,
    int col
){
    if(word.size() > grid[row].size() - col){
        return false;
    }

    for(int i = 0; i < word.size(); i++){
        if (grid[row][col+i] != word[i]){
            return false;
        }
    }

    return true;
}


bool matches_vertical(
    const std::vector<std::string>& grid,
    const std::string& word,
    int row,
    int col
){
    if(word.size() > grid.size() - row){
        return false;
    }

    for(int i = 0; i < word.size(); i++){
        if (grid[row + i][col] != word[i]){
            return false;
        }
    }

    return true;
}


void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found)
{
    // Create a vector containing just #
    for (int row = 0; row < grid.size(); row++){
        solution.push_back(
            std::string(grid[row].size(), '#')
        );
    }

    // search for each word
    for (int w = 0; w < words.size(); w++){
        
        const std::string& word = words[w];
        bool found = false;

        // search each row
        for (int row = 0; row < grid.size() && !found; row++){
            // search for each column
            for (int col = 0; col < grid[row].size() && !found; col++){
                if (matches_horizontal(grid, word, row, col) ){
                    // Copy matching letters
                    for(int i = 0; i< word.size() ; i++){
                        solution[row][col + i] = word[i];
                    }

                    found = true;
                    
                }
                else if(matches_vertical(grid, word, row, col)){
                    
                    for(int i = 0; i< word.size() ; i++){
                        solution[row + i][col] = word[i];
                    }

                    found = true;
                }
            }
        }

        if(!found){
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

    return 0;

}