// Persistent Binary Trie (31-bit non-neg) & String Trie.
// Binary: rt[i]=modify(rt[i-1], x, +1); cnt < x: sum_smaller(rt[i], x);
// String: rt[i]=set_val(rt[i-1], s, v); auto p=get(rt[i], s); (val = p ? p->val : -1)
const int MD = 30;
struct node_bin {
    node_bin *child[2] = {nullptr, nullptr};
    int val = 0;
};
using pnode_bin = node_bin*;
pnode_bin copy_node(pnode_bin cur) { return cur ? new node_bin(*cur) : new node_bin(); }
pnode_bin modify(pnode_bin cur, int key, int inc, int id = MD) {
    pnode_bin ans = copy_node(cur);
    ans->val += inc;
    if (id >= 0) {
        int to = (key >> id) & 1;
        ans->child[to] = modify(ans->child[to], key, inc, id - 1);
    }
    return ans;
}
int sum_smaller(pnode_bin cur, int key, int id = MD) {
    if (!cur || id < 0) return 0; // strictly smaller (return cur->val if <=)
    int to = (key >> id) & 1;
    if (to) return (cur->child[0] ? cur->child[0]->val : 0) + sum_smaller(cur->child[1], key, id - 1);
    return sum_smaller(cur->child[0], key, id - 1);
}
struct node_str {
    node_str *child[26]{};
    int val = -1;
};
using pnode = node_str*;
pnode copy_node(pnode cur) { return cur ? new node_str(*cur) : new node_str(); }
pnode set_val(pnode cur, const string &key, int val, int id = 0) {
    pnode ans = copy_node(cur);
    if (id >= (int)key.size()) ans->val = val;
    else { int t = key[id] - 'a'; ans->child[t] = set_val(ans->child[t], key, val, id + 1); }
    return ans;
}
pnode get(pnode cur, const string &key, int id = 0) {
    if (!cur || id >= (int)key.size()) return cur;
    return get(cur->child[key[id] - 'a'], key, id + 1);
}
