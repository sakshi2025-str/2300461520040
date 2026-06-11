#include <bits/stdc++.h>
using namespace std;

struct Notification {
    string id;
    string type;
    string message;
    long long timestamp;
};

struct HeapNode {
    double priority;
    Notification notification;

    bool operator>(const HeapNode &other) const {
        return priority > other.priority;
    }
};

class PriorityInbox {
private:
    unordered_map<string, int> weight = {
        {"Placement", 10},
        {"Result", 8},
        {"Event", 5}
    };

    double calculatePriority(const Notification &n) {
        int w = weight.count(n.type) ? weight[n.type] : 1;

        // Weight dominates, timestamp breaks ties
        return (w * 1000000.0) + n.timestamp;
    }

public:
    vector<Notification> getTop10(vector<Notification> &notifications) {

        priority_queue<
            HeapNode,
            vector<HeapNode>,
            greater<HeapNode>
        > minHeap;

        for (auto &n : notifications) {

            double priority = calculatePriority(n);

            if (minHeap.size() < 10) {
                minHeap.push({priority, n});
            }
            else if (priority > minHeap.top().priority) {
                minHeap.pop();
                minHeap.push({priority, n});
            }
        }

        vector<pair<double, Notification>> temp;

        while (!minHeap.empty()) {
            temp.push_back(
                {minHeap.top().priority,
                 minHeap.top().notification}
            );
            minHeap.pop();
        }

        sort(temp.begin(), temp.end(),
             [](auto &a, auto &b) {
                 return a.first > b.first;
             });

        vector<Notification> result;

        for (auto &x : temp)
            result.push_back(x.second);

        return result;
    }
};

int main() {

    vector<Notification> notifications = {
        {"1","Result","mid sem",1713808290},
        {"2","Placement","CSX Corporation hiring",1713808278},
        {"3","Event","farewell",1713808266},
        {"4","Result","project-review",1713808242},
        {"5","Result","external",1713808230},
        {"6","Placement","AMD hiring",1713808182},
        {"7","Placement","Google hiring",1713808170},
        {"8","Result","Semester Result",1713808160},
        {"9","Event","Tech Fest",1713808150},
        {"10","Placement","Microsoft hiring",1713808140},
        {"11","Result","Lab Result",1713808130},
        {"12","Event","Sports Meet",1713808120}
    };

    PriorityInbox inbox;

    vector<Notification> top10 =
        inbox.getTop10(notifications);

    cout << "TOP 10 NOTIFICATIONS\n\n";

    for (int i = 0; i < top10.size(); i++) {
        cout << i + 1 << ". "
             << top10[i].type
             << " - "
             << top10[i].message
             << "\n";
    }

    return 0;
}