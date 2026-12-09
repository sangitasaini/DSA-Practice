
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool isPossible(vector<int>& arr, int students, int maxPages) {

    int studentCount = 1;
    int pages = 0;

    for(int i = 0; i < arr.size(); i++) {

        if(arr[i] > maxPages) {
            return false;
        }

        if(pages + arr[i] <= maxPages) {
            pages += arr[i];
        }
        else {
            studentCount++;
            pages = arr[i];
        }

        if(studentCount > students) {
            return false;
        }
    }

    return true;
}

int bookAllocation(vector<int>& arr, int students) {

    int n = arr.size();

    if(students > n) {
        return -1;
    }

    int sum = 0;
    int maxi = 0;

    for(int i = 0; i < n; i++) {
        sum += arr[i];
        maxi = max(maxi, arr[i]);
    }

    int start = maxi;
    int end = sum;
    int ans = -1;

    while(start <= end) {

        int mid = start + (end - start) / 2;

        if(isPossible(arr, students, mid)) {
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

    vector<int> arr = {12, 34, 67, 90};
    int students = 2;

    cout << "Minimum maximum pages: "
         << bookAllocation(arr, students);

    return 0;
}
