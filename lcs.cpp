#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <chrono>
using namespace std;

int LCS(string str1, string str2) {
    vector<vector<int>> memo(str1.size() + 1, vector<int>(str2.size() + 1, 0));

    // iterate over each cell
    for (int i = 1; i < str1.size() + 1; i++) {
        for (int j = 1; j < str2.size() + 1; j++) {
            if (str1.at(i - 1) == str2.at(j - 1)) {
                memo[i][j] = 1 + memo[i - 1][j - 1];
            }
            else {
                memo[i][j] = max(memo[i][j - 1], memo[i - 1][j]);
            }
        }
    }
    return memo[str1.size()][str2.size()];
}

int main(){
    // reading the csv file
    ifstream file("LCS_Data.csv");
    string line;
    vector<vector<string>> data;        // a 2D vector to store the table

    // reading the file line by line
    while (getline(file, line)) {
        stringstream ss(line);      // make a string stream
        string cell;
        vector<string> row;         // to store cells in a row

        // extracting each cell separated by a comma
        while (getline(ss, cell, ',')){
            row.push_back(cell);
        }
        data.push_back(row);
    }
    int n = data.size();
    vector<vector<int>> lcsTable(n, vector<int>(n, 0));
    vector<vector<double>> timeTable(n, vector<double>(n, 0.0));

    // checking
    // cout << data[0][1] << endl;

    
    for (int i = 0; i < data.size(); i++) {
        for (int j = 0; j < data.size(); j++) {
            if (data[i].size() > 1 && data[j].size() > 1){

                auto start = chrono::high_resolution_clock::now();

                lcsTable[i][j] = LCS(data[i][1], data[j][1]);

                auto end = chrono:: high_resolution_clock::now();
                chrono::duration<double> elapsed = end - start;

                cout << "Computation time for sequence: [" 
                     << i << "][" << j << "]: "
                     << elapsed.count() << " seconds\n\n";
                timeTable[i][j] = elapsed.count();
            }
        }
    }

    cout << "==============LCS Table===============" << endl;
    for (int i = 0; i < lcsTable.size(); i++) {
        for (int j = 0; j < lcsTable.size(); j++) {
            cout << lcsTable[i][j] << " ";
        }
        cout << endl;
    }
    cout << "\n=========== Time Table (seconds) ==========\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << timeTable[i][j] << " ";
        }
        cout << endl;
    }

    
    return 0;
}