#include <map>
#include <set>
#include <iostream>
#include <fstream>
using namespace std;

struct offer{
    string supplier;
    double price;
};

typedef map<string,set<offer>> bids;

bool operator < (const offer &o1, const offer &o2){
    return(o1.price<o2.price);
}

int main() {
    ifstream input("sample_offers.txt");
    string sup, itm;
    double prc;
    bids receivedOffers = {};
    while (input >> sup >> itm >> prc) {
        offer currentOffer = {sup, prc};
        receivedOffers[itm].insert(currentOffer);
    }
    input.close();
    for (const auto &item:receivedOffers) {
        cout <<item.first << ":" << endl;
        for (const auto & oo:item.second)
            cout << " " << oo.supplier << " " << oo.price << endl;
    }
    return 0;
}