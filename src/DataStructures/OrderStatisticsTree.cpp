#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
// Use pair<T, int> for multiset.
// *st.find_by_order(k): k-th smallest (0-indexed, returns iterator!)
// st.order_of_key(val): count elements strictly < val
template <class T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
