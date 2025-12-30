# Report for Phase 2 (Team 2)

This report explains the phase 2 command implenemtation with a focus on code snippets and key algorithms:

1. **SORT**
2. **GROUP BY**
3. **ORDER BY**
4. **Partition Hash Join**

---

## 1. SORT Command

### **Parsing**

- Extracts the table name, column(s) to sort by, and the sorting order (`ASC` or `DESC`).
- Validates the syntax of the query (e.g., checks for keywords like `BY` and `IN`).
- Stores the extracted details (table name, column names, sorting order) in the `parsedQuery` object for later use.

---

### **Semantic Validation**

1. The table exists in the `tableCatalogue`.
2. The specified columns exist in the table.

---

### **Execution**
The execution phase performs the sorting operation. It supports **in-memory sorting** for small datasets and **external sorting** for large datasets.

#### **Retrieve Table and Columns**
The table is fetched from the `tableCatalogue`, and the indices of the columns to sort by are identified.

```cpp
Table* table = tableCatalogue.getTable(parsedQuery.sortRelationName);
for (const auto& column : parsedQuery.sortColumns) {
    colind.push_back(table->getColumnIndex(column));
}
```

#### **In-Memory Sorting**
If the table fits in memory, the rows are sorted using `std::sort` with a custom comparator. The comparator compares rows based on the specified column indices.

```cpp
sort(v.begin(), v.end(), sortComparator);
```

#### **External Sorting (K-Way Merge)**
For large datasets, the table is divided into smaller blocks, each block is sorted, and the sorted blocks are merged using a **K-Way Merge** algorithm. A priority queue is used to efficiently merge the sorted blocks.

```cpp
priority_queue<pair<vector<int>, int>, vector<pair<vector<int>, int>>, sortComparator1> pq;
for (int i = 0; i < pageCursor.size(); i++) {
    pq.push({pageCursor[i].getNext(), i});
}
while (!pq.empty()) {
    pair<vector<int>, int> pp = pq.top();
    pq.pop();
    v1.push_back(pp.first);
    if (v1.size() == table->maxRowsPerBlock) {
        bufferManager.writePage(table->tableName, pg, v1, count);
        v1.clear();
    }
}
```

#### **Write Sorted Rows**
The sorted rows are written into a new table, and the `tableCatalogue` is updated.

```cpp
bufferManager.writePage(table->tableName, pg, v, count);
```

---

## 2. GROUP BY Command

### **Parsing**

- Extracts the grouping column, aggregate function (e.g., `SUM`, `COUNT`), and table name.
- Validates the syntax of the query (e.g., checks for keywords like `BY`, `FROM`, and `RETURN`).
- Stores the extracted details in the `parsedQuery` object for later use.

---

### **Semantic Validation**

1. The table exists in the `tableCatalogue`.
2. The grouping and aggregate columns exist in the table.

---

### **Execution**
The execution phase groups rows based on the specified column and computes aggregate values.

#### **Retrieve Table and Columns**
The table is fetched from the `tableCatalogue`, and the indices of the grouping and aggregate columns are identified.

```cpp
Table* table = tableCatalogue.getTable(parsedQuery.groupRelationName);
colindg = table->getColumnIndex(parsedQuery.groupColumn1Name);
```

#### **Sort Rows by Grouping Column**
The rows are sorted based on the grouping column to facilitate grouping. A custom comparator (`groupComparator`) is used for sorting.

```cpp
sort(v.begin(), v.end(), groupComparator);
```

#### **Compute Aggregates**
The sorted rows are iterated through, and aggregates (e.g., `SUM`, `COUNT`, `AVG`) are computed for each group. If a new group is encountered, a new aggregate object is created.

```cpp
if (v3.empty() || v3[0]->id != row2[colindg]) {
    Prop* z3 = new Prop(row2[colindg], row2[colindg2], row2[colindg3]);
    v3.push_back(z3);
} else {
    v3[0]->sum += row2[colindg2];
    v3[0]->count += 1;
    v3[0]->avg = (v3[0]->sum) / (v3[0]->count);
}
```

#### **Write Grouped Results**
The grouped results are written into a new table.

```cpp
groupTable->writeRow({v3[0]->id, z6});
```

---

## 3. ORDER BY Command

### **Parsing**

- Extracts the column name, sorting order (`ASC` or `DESC`), and table name.
- Validates the syntax of the query (e.g., checks for keywords like `BY` and `ON`).
- Stores the extracted details in the `parsedQuery` object for later use.

---

### **Semantic Validation**

1. The table exists in the `tableCatalogue`.
2. The specified column exists in the table.

---

### **Execution**
The execution phase orders rows based on the specified column.

#### **Retrieve Table and Column**
The table is fetched from the `tableCatalogue`, and the index of the column to order by is identified.

```cpp
Table* table = tableCatalogue.getTable(parsedQuery.orderRelationName);
colinds = table->getColumnIndex(parsedQuery.orderColumnName);
```

#### **In-Memory Sorting**
If the table fits in memory, the rows are sorted using `std::sort` with a custom comparator (`orderComparator`).

```cpp
sort(v.begin(), v.end(), orderComparator);
```

#### **Write Ordered Rows**
The ordered rows are written into a new table.

```cpp
bufferManager.writePage(sortedTable->tableName, pg, v, count);
```

---

## 4. Partition Hash Join

### **Parsing**

- Extracts the relation names, join columns, and join condition.
- Validates the syntax of the query (e.g., checks for keywords like `ON`).
- Stores the extracted details in the `parsedQuery` object for later use.

---

### **Semantic Validation**

1. Both tables exist in the `tableCatalogue`.
2. The specified columns exist in their respective tables.

---

### **Execution**
The execution phase joins two tables based on a specified condition using a hash-based approach.

#### **Build Hash Table**
A hash table is built for the smaller table, using the join column as the key. Each key maps to a list of rows that have the same value in the join column.

```cpp
unordered_map<int, vector<vector<int>>> hashTable;
while (!smallerRow.empty()) {
    int hashKey = smallerRow[smallerTableIndex];
    hashTable[hashKey % 9].push_back(smallerRow);
    smallerRow = smallerCursor.getNext();
}
```

#### **Probe Hash Table**
For each row in the larger table, the hash key is computed, and the hash table is probed for matching rows. Matching rows are combined to form the result.

```cpp
if (hashTable.find(hashKey) != hashTable.end()) {
    for (const auto& matchingRow : hashTable[hashKey]) {
        if (largerRow[largerTableIndex] == matchingRow[smallerTableIndex]) {
            resrow = largerRow;
            resrow.insert(resrow.end(), matchingRow.begin(), matchingRow.end());
        }
    }
}
```

#### **Write Joined Rows**
The joined rows are written into a new table.

```cpp
restable->writeRow<int>(resrow);
```

---

## Assumptions

- If an empty table is generated, it gives segmentation fault, so it is assumed that a non empty generated.

---

## Contribution

- Rohan(2022101072) - group by, order by, report
- Bharath(2022101044) - syntactic and, semantic parsing, join, report
- Ranjan(2023900028) - sort, report

---