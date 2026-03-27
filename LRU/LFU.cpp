#include <iostream>
#include <list>
#include <unordered_map>
#include <map>
#include <string>
using namespace std;

template <typename K, typename V>
class LFUInfo
{
public:
    explicit LFUInfo(size_t m) : capacity(m) {}

    bool get(const K &key, V &out)
    {
        auto iter = m_mapkv.find(key);
        if (iter == m_mapkv.end())
        {
            return false;
        }

        out = iter->second;
        int &freq = m_mapkint[key];
        m_mapintlist[freq].remove(key);
        if (m_mapintlist[freq].empty())
        {
            m_mapintlist.erase(freq);
        }

        freq++;
        m_mapintlist[freq].emplace_front(key);

        return true;
    }

    void put(const K &key, V value)
    {
        auto iter = m_mapkv.find(key);
        if (iter != m_mapkv.end())
        {
            iter->second = std::move(value);
            int &freq = m_mapkint[key];
            m_mapintlist[freq].remove(key);
            if (m_mapintlist[freq].empty())
            {
                m_mapintlist.erase(freq);
            }

            freq++;
            m_mapintlist[freq].emplace_front(key);

            return;
        }

        if (m_mapkv.size() == capacity)
        {
            auto it = m_mapintlist.begin();
            K tmpkey = it->second.back();
            it->second.pop_back();
            if (m_mapintlist[it->first].empty())
            {
                m_mapintlist.erase(it->first);
            }
            m_mapkv.erase(tmpkey);
            m_mapkint.erase(tmpkey);
        }

        m_mapkv.emplace(key, value);
        m_mapkint.emplace(key, 0);
        m_mapintlist[0].emplace_front(key);
    }

    void debug_print()
    {
        for(auto iter=m_mapintlist.begin();iter!=m_mapintlist.end();iter++)
        {
            cout<<"freq: "<<iter->first<<endl;
            auto lst=iter->second;
            for(auto it=lst.begin();it!=lst.end();it++)
            {
                cout<<"key: "<<*it<<" value:"<<m_mapkv[*it]<<endl;
            }
            cout<<"================"<<endl;
        }
    }

private:
    size_t capacity;
    unordered_map<K, V> m_mapkv;              // 存储键值对，方便快速查找。
    unordered_map<K, int> m_mapkint;          // 记录每个 key 的访问频率。
    map<int, list<K>> m_mapintlist; // 记录每个频率下有哪些 key，用 list 维护访问顺序（最近使用的在头部）。
};

int main()
{
    LFUInfo<int, string> lfu(3);
    lfu.put(1, "A");
    lfu.put(2, "B");
    lfu.put(3, "C");

    lfu.debug_print();

    string out;
    if (lfu.get(2, out))
    {
        cout << "get lfu 2:" << out << endl;
    }
    lfu.debug_print();

    if (lfu.get(1, out))
    {
        cout << "get lfu 1:" << out << endl;
    }
    lfu.debug_print();

    lfu.put(4, "D");
    lfu.debug_print();

    lfu.get(1, out);
    lfu.get(1, out);
    lfu.get(1, out);
    lfu.get(1, out);
    lfu.debug_print();


    lfu.put(4, "F");
    lfu.debug_print();
}