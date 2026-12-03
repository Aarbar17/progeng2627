#include <iostream>
#include <vector>

void rows_checker(std::vector<std::string> grid, std::vector<std::string> words, std::vector<std::string>& solution, std::vector<std::string>& not_found){
    std::string tmp;
    std::string word;
    bool last=false;
    int count=0;

    solution=grid;
    for(int row=0; row<grid.size(); row++){
        for(int col=0; col<grid[0].size(); col++){
            solution[row][col] = '#';
        }
    }

    while(last==false){
        bool found=false;
        for(int row=0; row<grid.size(); row++){
            for(int col=0; col<grid[0].size(); col++){

                if(words[count][0]==grid[row][col]){
                    int i=1;

                    while(col+i-1<grid[0].size() && word.size()<words[count].size()){
                        word.push_back(grid[row][col+i-1]);
                        i++;
                    }

                    if(words[count]==word){
                        found=true;
                        int index=0;
                        for(int j=0; j<grid[0].size();j++){

                            if(j>=col && j<col+word.size()){
                                solution[row][j] = word[index];
                                index++;
                            }
                        }
                    }
                    word.clear();
                }
            }
        }
        if(found==false){
            not_found.push_back(words[count]);
        }

        count++;
        if(count>=words.size()){
            last=true;
        }
    }
}

void columns_checker(std::vector<std::string> grid, std::vector<std::string> words, std::vector<std::string>& solution, std::vector<std::string>& not_found){
    std::string tmp;
    std::string word;
    bool last=false;
    int count=0;

    while(last==false){
        bool found=false;
        for(int col=0; col<grid[0].size(); col++){
            for(int row=0; row<grid.size(); row++){

                if(words[count][0]==grid[row][col]){
                    int i=1;

                    while(row+i-1<grid.size() && word.size()<words[count].size()){
                        word.push_back(grid[row+i-1][col]);
                        i++;
                    }

                    if(words[count]==word){
                        found=true;
                        int index=0;
                        for(int j=0; j<grid.size();j++){

                            if(j>=row && j<row+word.size()){
                                solution[j][col] = word[index];
                                index++;
                            }
                        }
                    }
                    word.clear();
                }
            }
        }
        if(found==false){
            not_found.push_back(words[count]);
        }

        count++;
        if(count>=words.size()){
            last=true;
        }
    }
}

void find_words(std::vector<std::string> grid, std::vector<std::string> words, std::vector<std::string>& solution, std::vector<std::string>& not_found){
    rows_checker(grid, words, solution, not_found);
    columns_checker(grid, words, solution, not_found);

    std::vector<std::string> missing;

    for (int i = 0; i < words.size(); i++) {
        int count = 0;

        for (int j = 0; j < not_found.size(); j++) {
            if (words[i] == not_found[j]) {
                count++;
            }
        }

        if (count >= 2) {
            missing.push_back(words[i]);
        }
    }

    not_found = missing;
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