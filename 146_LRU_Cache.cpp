/*146. LRU Cache
(Medium / Hash Table - Linked List - Design - Doubly-Linked List)

Design a data structure that follows the constraints of a Least Recently Used
(LRU) cache.

Implement the LRUCache class:

LRUCache(int capacity) Initialize the LRU cache with positive size capacity.

int get(int key) Return the value of the key if the key exists, otherwise return
-1.

void put(int key, int value) Update the value of the key if the key exists.
Otherwise, add the key-value pair to the cache.

If the number of keys exceeds the capacity from this operation, evict the least
recently used key. The functions get and put must each run in O(1) average time
complexity.


Example 1:
Input
    ["LRUCache", "put", "put", "get", "put", "get", "put", "get", "get", "get"]
    [[2], [1, 1], [2, 2], [1], [3, 3], [2], [4, 4], [1], [3], [4]]
Output
    [null, null, null, 1, null, -1, null, -1, 3, 4]

Explanation
    LRUCache lRUCache = new LRUCache(2);
    lRUCache.put(1, 1); // cache is {1=1}
    lRUCache.put(2, 2); // cache is {1=1, 2=2}
    lRUCache.get(1);    // return 1
    lRUCache.put(3, 3); // LRU key was 2, evicts key 2, cache is {1=1, 3=3}
    lRUCache.get(2);    // returns -1 (not found)
    lRUCache.put(4, 4); // LRU key was 1, evicts key 1, cache is {4=4, 3=3}
    lRUCache.get(1);    // return -1 (not found)
    lRUCache.get(3);    // return 3
    lRUCache.get(4);    // return 4

Constraints:
    1 <= capacity <= 3000
    0 <= key <= 10^4
    0 <= value <= 10^5
    At most 2 * 10^5 calls will be made to get and put.


 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
*/

#include <cstddef>       // std::size_t
#include <list>          // std::list
#include <unordered_map> // std::unordered_map
#include <utility>       // std::pair

class LRUCache {
public:
  // Constraint assumption capacity >= 1.
  // Production code:  validate and throw exception if failed check
  LRUCache(int capacity) : max_size(capacity) {}

  int get(int key) {
    auto mapIt = lruMap.find(key);
    if (mapIt == lruMap.end())
      return -1;

    // Found iterator, get the value and move the element to front of list
    int ret = (mapIt->second)->second;
    valueList.splice(valueList.begin(), valueList, mapIt->second);
    return ret;
  }

  void put(int key, int value) {
    auto mapIt = lruMap.find(key);
    if (mapIt == lruMap.end()) {
      // Key is not in the map, add to list and map
      valueList.emplace_front(key, value);
      lruMap.emplace(key, valueList.begin());

      // check if adding exceeded size if so drop last list element
      if (valueList.size() > max_size) {
        // remove the key & iterator from lruMap using the last key from the
        // list
        lruMap.erase(valueList.back().first);
        // remove the last element from valueList
        valueList.pop_back();
      }
    } else {
      // Key exists in map, update the value and splice to front of list
      (mapIt->second)->second = value;
      valueList.splice(valueList.begin(), valueList, mapIt->second);
    }
  }

private:
  const std::size_t max_size;
  std::list<std::pair<int, int>> valueList;

  using ListIter = std::list<std::pair<int, int>>::iterator;
  std::unordered_map<int, ListIter> lruMap;
};

/*
Local Test Main
#include <iostream>      // std::cout

int main() {
  //"LRUCache", "put", "put", "get", "put", "get", "put", "get", "get", "get"};
  //[[2], [1, 1], [2, 2], [1], [3, 3], [2], [4, 4], [1], [3], [4]];
  LRUCache *obj = new LRUCache(2);
  obj->put(1, 1);
  obj->put(2, 2);
  std::cout << obj->get(1) << std::endl;
  obj->put(3, 3);
  std::cout << obj->get(2) << std::endl;
  obj->put(4, 4);
  std::cout << obj->get(1) << std::endl;
  std::cout << obj->get(3) << std::endl;
  std::cout << obj->get(4) << std::endl;
  delete obj;
}
*/
