#include <iostream>
#include <vector>
#include <chrono>
#include <list>
#include <queue>
#include <algorithm>
#include <climits>
#include "HashInventory.hpp"
#include "Inventory.hpp"
#include "Compare.hpp"
#include "ItemGenerator.hpp"
#include "ItemAVL.hpp"
#include "Item.hpp"
#include "TreeInventory.hpp"
using namespace std;
using namespace std::chrono;

/*
template <typename Comparator, typename Container>
double timeContains(int n)
{
    Inventory<Comparator, Container> inv;
    itemGenerator gen(42):

    for(int i = 0; i < n; i++)
    {
        inv.insert(gen.randomItem());
    }

    vector<string> contained, missing;

    for(int i = 0; i < 100; i++)
    {
        contained.push_back(gen.randomUsedName());
    }

    for (int i; i < 100; i++)
    {
        missing.push_back(gen.randomItem().name_);
    }

    double total = 0;

    auto measure = [&](string name)
    {
        auto sec = chrono::high_resolution_clock::now();
        inv.contains(name);
        auto caluate = chrono::high_resolution_clock::now();

        total += chrono::duration_cast<
        chrono::microseconds>(caluate-sec).count();
    };

    for(auto &x: contained) measure(x);
    for(auto &x: missing) measure(x);

    return total/200;
}

template <typename Comparator, typename Container>
double timeQuery(int n)
{
    Inventory<Comparator, Container> inv;
    ItemGenerator gen(42):

    for(int i = 0; i < n; i++)
    {
        inv.insert(gen.randomItem());
    }

    double total = 0;

    for(int i = 0; i < 10; i++)
    {
        Item start(gen.randomUsedName());
        Item end(gen.randomUsedName());

        if (end < start)
        {
            swap(start, end);
        }

        auto sec = chrono::high_resolution_clock::now();
        inv.query(start, end);
        auto caluate = chrono::high_resolution_clock::now();

        total += chrono::duration_cast<
        chrono::microseconds>(caluate-sec).count();

    }

    return total/10;
}

int main() {
    std::vector<int> sizes = {1000, 2000, 3000, 4000};

    for(int n : sizes)
    {
        std::cout << "n = " << n << std::endl;

        std::cout << "Vector: "
        <<timeContains<CompareItemName,std::vector<Item>> (n) << std::endl;

        std::cout << "List: "
        <<timeContains<CompareItemName, std::list<Item>> (n) << std::endl;

        std::cout << "Hash: "
        <<timeContains<CompareItemName,std::unordered_set<Item>> (n) << std::endl;

        std::cout << "Tree: "
        <<timeContains<CompareItemName, Tree> (n) << std::endl;
    }
}
*/
template<typename Type>
double timeContains(Type& inv,
                    const vector<string>& contained,
                    const vector<string>& missing)
{
    long long total = 0;

    for (const auto& name : contained) 
    {
        auto start = high_resolution_clock::now();
        inv.contains(name);
        auto end = high_resolution_clock::now();
        total += duration_cast<microseconds>(end - start).count();
    }

    for (const auto& name : missing) 
    {
        auto start = high_resolution_clock::now();
        inv.contains(name);
        auto end = high_resolution_clock::now();
        total += duration_cast<microseconds>(end - start).count();
    }

    return total / 200.0;
}

template<typename Type>
double timeQueryName(Type& inv, ItemGenerator& gen)
{
    using namespace std::chrono;
    
    long long total = 0;

    for (int i = 0; i < 10; i++)
    {
        std::string a = gen.randomUsedName();
        std::string b = gen.randomUsedName();

        Item start(a, 0, NONE);
        Item end(b, 0, NONE);

        if (CompareItemName::lessThan(end, start))
            std::swap(start, end);

        auto t1 = high_resolution_clock::now();
        inv.query(start, end);
        auto t2 = high_resolution_clock::now();

        total += duration_cast<microseconds>(t2 - t1).count();

    }

    return total / 10.0;
}

template<typename Type>
double timeQueryWeight(Type& inv, ItemGenerator& gen) 
{
    using namespace std::chrono;
    const float MIN_WEIGHT = 0.0;
    const float MAX_WEIGHT = 100.0;


    long long total = 0;

    for (int i = 0; i < 10; i++)
    {
        float weight = gen.randomFloat(MIN_WEIGHT, MAX_WEIGHT);

        Item start("start", weight, NONE);
        Item end("end", weight + 0.1f, NONE);

        auto t1 = high_resolution_clock::now();
        inv.query(start, end);
        auto t2 = high_resolution_clock::now();

        total += duration_cast<microseconds>(t2 - t1).count();
    }

    return total / 10.0;
}

int main()
{
    vector<int> sizes = {1000, 2000, 4000, 8000};

    for (int n : sizes) 
    {
        cout << "Testing n = " << n << endl;
        
       // ---------Contains----------------- 
        
       ItemGenerator gen(42);

       Inventory<CompareItemName> vecInv;
       Inventory<CompareItemName, list<Item>> listInv;
       Inventory<CompareItemName, unordered_set<Item>> hashInv;
       Inventory<CompareItemName, Tree> treeInv;

       for (int i = 0; i < n; i++) 
       {
        Item item = gen.randomItem();
        vecInv.pickup(item);
        listInv.pickup(item);
        hashInv.pickup(item);
        treeInv.pickup(item);
       }

       vector<string> contained;
       vector<string> missing;

       for (int i = 0; i < 100; i++)
       {
        contained.push_back(gen.randomUsedName());
       }

       for (int i = 0; i < 100; i++)
       {
        missing.push_back(gen.randomItem().name_);
       }

       cout << "Vector average contains: "
            << timeContains(vecInv, contained, missing) << " us" << endl;

       cout << "List average contains: "
            << timeContains(listInv, contained, missing) << " us" << endl;

       cout << "Hash average contains: "
            << timeContains(hashInv, contained, missing) << " us" << endl;

       cout << "Tree average contains: "
            << timeContains(treeInv, contained, missing) << " us" << endl;

       cout << "---------------------------" << endl; 

       // -------- Query: CompareItemName--------

        ItemGenerator genName(42);

        Inventory<CompareItemName> VecInvName;
        Inventory<CompareItemName, list<Item>> listInvName;
        Inventory<CompareItemName, unordered_set<Item>> hashInvName;
        Inventory<CompareItemName, Tree> treeInvName;

        for (int i = 0; i < n; i++)
        {
        Item item = genName.randomItem();
        VecInvName.pickup(item);
        listInvName.pickup(item);
        hashInvName.pickup(item);
        treeInvName.pickup(item);
        }

        cout << "Query(Name) Vector: "
            << timeQueryName(VecInvName, genName) << " us" << endl;

        cout << "Query(Name) List: "
            << timeQueryName(listInvName, genName) << " us" << endl;

        cout << "Query(Name) Hash: "
            << timeQueryName(hashInvName, genName) << " us" << endl;

        cout << "Query(Name) Tree: "
            << timeQueryName(treeInvName, genName) << " us" << endl;

        cout << "---------------------------" << endl;

        // ------------Query: CompareItemWeight-------------

        ItemGenerator genWeight(42);

        Inventory<CompareItemWeight> VecInvWeight;
        Inventory<CompareItemWeight, list<Item>> listInvWeight;
        Inventory<CompareItemWeight, unordered_set<Item>> hashInvWeight;
        Inventory<CompareItemWeight, Tree> treeInvWeight;

        for (int i = 0; i < n; i++)
        {
        Item item = genWeight.randomItem();
        VecInvWeight.pickup(item);
        listInvWeight.pickup(item);
        hashInvWeight.pickup(item);
        treeInvWeight.pickup(item);
        }

        cout << "Query(Weight) Vector: "
            << timeQueryWeight(VecInvWeight, genWeight) << " us" << endl;

        cout << "Query(Weight) List: "
            << timeQueryWeight(listInvWeight, genWeight) << " us" << endl;

        cout << "Query(Weight) Hash: "
            << timeQueryWeight(hashInvWeight, genWeight) << " us" << endl;

        cout << "Query(Weight) Tree: "
            << timeQueryWeight(treeInvWeight, genWeight) << " us" << endl;

        cout << "---------------------------" << endl;

    }

    return 0;
}