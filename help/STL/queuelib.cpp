#include <iostream>
#include <queue>
using namespace std;

void showq(queue<int> Q) {
    queue<int> sq = Q;
    while (!sq.empty()) {
        cout << sq.front() << " "; sq.pop();
    }
}
int main() {
    queue<int> q;
    for (int i = 1; i <= 5; i++) q.push(i * 10);
    showq(q);
    for (int i = 1; i <= 5; i++) {
        q.pop();
        showq(q);
    }
}