# Time Complexity Analysis

| Operation | Unsorted Dynamic Array | Sorted Array + Binary Search | AVL Tree |
|---|---|---|---|
| Search | O(n) | O(log n) | O(log n) |
| Insert | O(n) duplicate check + O(1) amortized append | O(log n) search + O(n) shift | O(log n) |
| Update (non-key fields) | O(n) | O(log n) | O(log n) |
| Delete | O(n) search + O(1) swap with last | O(log n) search + O(n) shift | O(log n) |
| Space | O(n) | O(n) | O(n) |

Best cases: unsorted search O(1) (first record); sorted insert/delete O(log n) (at the end, nothing to shift).

## Measured results

148,978 records, average microseconds per operation (menu option 8; g++ -O2, Linux, one run).

| Structure | Search | Update | Delete | Insert |
|---|---|---|---|---|
| Unsorted Dynamic Array | 257.7 | 255.1 | 256.4 | 524.8 |
| Sorted Array + Binary Search | 0.48 | 0.36 | 1807.0 | 1691.5 |
| AVL Tree | 0.42 | 0.34 | 1.00 | 0.77 |

Times depend on the computer; run option 8 to get your own values.

## Conclusion

The AVL Tree is the best general choice for frequent insertions and deletions. The sorted array searches
about as fast, but must shift records on every insertion or deletion. The unsorted array is the simplest,
but has to scan record by record.
