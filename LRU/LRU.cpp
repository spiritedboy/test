#include <iostream>
#include <list>
#include <unordered_map>
#include <string>
using namespace std;

template <typename K, typename V>
class LRUInfo
{
public:
    explicit LRUInfo(size_t m) : captial(m) {}

    bool get(const K&key,V &out)
    {
        auto iter=index.find(key);
        if(iter==index.end())
        {
            return false;
        }

        item.splice(item.begin(),item,iter->second);
        out=iter->second->second;
        return true;
    }

    void put(const K&key,V value)
    {
        auto iter=index.find(key);
        if(iter!=index.end())
        {
            iter->second->second=std::move(value);
            item.splice(item.begin(),item,iter->second);
        }

        if(item.size()==captial)
        {
            auto old=item.back();
            index.erase(old.first);
            item.pop_back();
        }

        item.emplace_front(make_pair(key,std::move(value)));
        index[item.front().first]=item.begin();
    }

    void debug_print()
    {
        cout<<"LRUInfo: ";
        for(auto iter=item.begin();iter!=item.end();iter++)
        {
            cout<<"("<<iter->first<<":"<<iter->second<<")->";
        }
        cout<<endl;
    }

private:
    size_t captial;
    list<pair<K, V>> item;
    unordered_map<K, decltype(item.begin())> index;
};

int main()
{
    LRUInfo<int,string> lru(3);
    lru.put(1,"A");
    lru.put(2,"B");
    lru.put(3,"C");

    lru.debug_print();

    string out;
    if(lru.get(2,out))
    {
        cout<<"get lru 2:"<<out<<endl;
    }
    lru.debug_print();

    if(lru.get(1,out))
    {
        cout<<"get lru 1:"<<out<<endl;
    }
    lru.debug_print();

    lru.put(4,"D");
    lru.debug_print();
}