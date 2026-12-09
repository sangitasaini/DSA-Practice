#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool isPossible(vector<int>& boards, int painters, int maxTime) {
    int painterCount = 1;
    int time = 0;

    for(int i = 0; i < boards.size(); i++) {

        if(boards[i] > maxTime) {
            return false;
        }

        if(time + boards[i] <= maxTime) {
            time += boards[i];
        }
        else {
            painterCount++;
            time = boards[i];
        }

        if(painterCount > painters) {
            return false;
        }
    }

    return true;
}

int painterPartition(vector<int>& boards, int painters) {

    int n = boards.size();

    if(painters > n) {
        return -1;
    }

    int sum = 0;
    int maxi = 0;

    for(int i = 0; i < n; i++) {
        sum += boards[i];
        maxi = max(maxi, boards[i]);
    }

    int start = maxi;
    int end = sum;
    int ans = -1;

    while(start <= end) {

        int mid = start + (end - start) / 2;

        if(isPossible(boards, painters, mid)) {
            ans = mid;
            end = mid - 1;
        }
        else {
            start = mid + 1;
        }
    }

    return ans;
}

int main() {

    vector<int> boards = {10, 20, 30, 40};
    int painters = 2;

    cout << "Minimum time required: "
         << painterPartition(boards, painters);

    return 0;
}
