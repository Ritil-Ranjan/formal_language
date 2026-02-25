template <typename T, typename U>
bool belongs_to(U element, T container){
    for(auto i:container) if (i == element) return 1;
    return 0;
}

template <typename T>
set <T> set_union(set <T> s1, set <T> s2){
    set <T> result;
    for(auto &i:s1) result.insert(i);
    for(auto &i:s2) result.insert(i);
    return result;
}

template <typename T>
set <T> set_subtraction(set <T> s1, set <T> s2){
    set <T> result;
    for(auto &i:s1) result.insert(i);
    for(auto &i:s2) result.erase(i);
    return result;
}

template <typename T>
set <T> intersection(set <T> s1, set <T> s2){
    set <T> result;
    for(auto &i:s1) result.insert(i);
    for(auto &i:result) if(!belongs_to(i, s2)) result.erase(i);
    return result;
}