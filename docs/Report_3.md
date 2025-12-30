
# Report for Phase 3 (Team 2)

This report explains the phase 3 command implementation with a focus on code snippets and key algorithms:

1. **SEARCH**
2. **INSERT**
3. **UPDATE**
4. **DELETE**

# SEARCH Command Implementation

The `SEARCH` command enables users to query a relation based on a specified filter condition on a single column using a binary operator. The filtered results are stored in a new relation. 

## Syntax

SYNTAX: res_table <- SEARCH FROM table_name WHERE column_name bin_op int_literal

## Components of Implementation

The `SEARCH` command is implemented in three primary stages:

### 1. `syntacticParseSEARCH()`

**Purpose**  
Validates the syntax of the `SEARCH` query.

**Process**
- Checks that the total number of tokens is exactly 9.
- Validates that the query has the format:  
  `res_table <- SEARCH FROM table_name WHERE column_name bin_op int_literal`
- Ensures:
  - `"FROM"` is at index 3.
  - `"WHERE"` is at index 5.
- Extracts and assigns:
  - `parsedQuery.searchResultRelationName` ← result relation (index 0)
  - `parsedQuery.searchRelationName` ← source table name (index 4)
  - `parsedQuery.searchFirstColumnName` ← column to filter on (index 6)
  - `parsedQuery.searchBinaryOperator` ← operator (`<`, `>`, `==`, etc., at index 7)
  - `parsedQuery.searchIntLiteral` ← right-hand side integer literal (index 8)
- Validates the binary operator.
- Validates the literal value using regex to confirm it is an integer.

**Data Structures Updated**
- `parsedQuery.searchResultRelationName`
- `parsedQuery.searchRelationName`
- `parsedQuery.searchFirstColumnName`
- `parsedQuery.searchBinaryOperator`
- `parsedQuery.searchIntLiteral`

**Errors Handled**
- Incorrect number of tokens
- Missing or misplaced `"FROM"` or `"WHERE"` keywords
- Invalid or unsupported binary operator
- Non-integer literal value

---

### 2. `semanticParseSEARCH()`

**Purpose**  
Performs semantic validation of the `SEARCH` query to ensure it refers to valid and consistent database entities.

**Process**
- Verifies that the result relation name (`parsedQuery.searchResultRelationName`) does **not already exist** in the table catalog.
- Checks that the source relation (`parsedQuery.searchRelationName`) **exists** in the catalog.
- Confirms that the specified column (`parsedQuery.searchFirstColumnName`) **exists** in the source table.

**Data Structures Checked**
- `tableCatalogue`

**Errors Handled**
- Result table name already exists (would overwrite existing data)
- Source table does not exist
- Specified column not found in the source table

### 3. `executeSEARCH()`

**Purpose**  
Performs the execution of the `SEARCH` query using B+ Tree indexing for efficient data filtering.

**Process**
1. **Load Metadata**
   - Retrieves the source table from the catalog (`tableCatalogue`).
   - Initializes a new result table with the same schema as the source table.

2. **Index-Based Search**
   - Determines the appropriate search method based on the operator (`<`, `=`, `>`).
   - Executes one of the following B+ Tree methods:
     - `searchLessThanRange()`
     - `searchkeyRange()`
     - `searchGreaterThanRange()`
   - Filters rows by traversing the B+ Tree index on the specified column.

3. **Write Results**
   - Appends the filtered rows into the result table.
   - Calls `blockify()` to organize rows into blocks for optimized storage.

4. **Build Index**
   - Constructs new B+ Tree indexes for each column in the result table.

**Data Structures Updated**
- `Table* table` (retrieved from `tableCatalogue`)
- `resultTable` (new table created)
- B+ Trees for result columns

**Design Decisions**
- **Efficient Search**: B+ Trees enable fast lookup and filtering.
- **Operator Handling**: Explicit handling of all three comparison operators.
- **Data Integrity**: Source table remains unchanged; results are saved in a new table.
- **Index Reuse**: Reuses indexing strategy in the output for consistent performance.


# INSERT Command implementation 

This document explains the implementation of the `INSERT` operation in the database engine, allowing the insertion of values into specified columns of a given table.

## Syntax
INSERT INTO table_name col1 = val1 col2 = val2 col3 = val3 ...


## Components of Implementation

The `INSERT` command is implemented in three primary stages:

### 1. `syntacticParseINSERT()`

**Purpose**:  
Validates the syntax of the `INSERT` query.

**Process**:
- Ensures token count is sufficient and structure begins with `INSERT INTO`.
- Captures the table name.
- Parses triplets of `column = value` starting from index 3.
- Validates:
  - The presence of an `=` sign.
  - That the value is a valid integer using regular expressions.

**Data Structures Updated**:
- `parsedQuery.insertRelationName`
- `parsedQuery.insertColumnNames`
- `parsedQuery.insertValues`

**Errors Handled**:
- Insufficient tokens
- Missing or incorrect `=`
- Non-integer value
- No columns specified

---

### 2. `semanticParseINSERT()`

**Purpose**:  
Checks the semantic validity of the query.

**Validations**:
- The table must exist in the catalog.
- Each specified column must be part of the table schema.

**Errors Handled**:
- Table does not exist
- Invalid column names

---

### 3. `executeINSERT()`

**Purpose**:  
Performs the actual insertion of data into the table.

**Execution Steps**:
1. Retrieves the target table.
2. Initializes a new row with zeroes.
3. Assigns values to the correct column indices.
4. Checks if a new block is required; increments metadata accordingly.
5. Loads the appropriate `Page` using `bufferManager`.
6. Updates each column's B+ tree index.
7. Adds the row to the page.
8. Writes the page back to disk and deletes the temporary in-memory page.
9. Increments the table’s `rowCount`.

**Key Operations**:
- Page management via `bufferManager`
- B+ tree index updates
- Metadata tracking for rows per block and block count


**Design Decisions**

- `parsedQuery`: Stores parsed query details.
- `Table`: Represents an in-memory table with metadata and indexing.
- `Page`: Represents a page/block of rows.
- `BPlusTree`: Used for indexing column values.
- `bufferManager`: Manages in-memory pages and disk I/O.

# UPDATE Command Implementation 

This document explains the implementation of the `UPDATE` operation in the database engine, enabling the modification of values in specific rows of a table based on a conditional filter.

## Syntax
UPDATE table_name WHERE column_name1 bin_op int_literal SET column_name2 = value

Where:
- `column_name1` is used to filter rows using a binary operator.
- `column_name2` is the column whose value will be updated.
- `bin_op` includes: `<`, `>`, `<=`, `>=`, `==`, `!=`.

---
## Components of Implementation

The `UPDATE` command is implemented in three primary stages:

### 1. `syntacticParseUPDATE()`

**Purpose**  
Validates the syntax of the `UPDATE` query.

**Process**
- Ensures token count is exactly 10 and checks the expected structure:
  - `UPDATE <table_name> WHERE <column_name1> <bin_op> <int_literal> SET <column_name2> = <value>`
- Parses:
  - Table name
  - Filter column
  - Target column
  - Binary operator (`<`, `>`, `<=`, `>=`, `==`, `!=`)
  - Integer literal for condition
  - Update value
- Validates:
  - Binary operator is one of the allowed operators.
  - Integer literal and update value are valid integers using regular expressions.

**Data Structures Updated**
- `parsedQuery.updateRelationName`
- `parsedQuery.updateFirstColumnName`
- `parsedQuery.updateLastColumnName`
- `parsedQuery.updateBinaryOperator`
- `parsedQuery.updateIntLiteral`
- `parsedQuery.updatevalue`

**Errors Handled**
- Incorrect token count or keyword positions
- Unsupported binary operator
- Non-integer literal or update value

---

### 2.`semanticParseUPDATE()`

**Purpose**  
Ensures that the referenced table and columns in the `UPDATE` query exist in the catalog.

**Process**
- Validates the existence of:
  - The table name in the catalog
  - The column used in the `WHERE` clause
  - The column used in the `SET` clause

**Data Structures Checked**
- `tableCatalogue` for table and column existence

**Errors Handled**
- Non-existent table
- Non-existent columns in the context of the table

---

### 3.`executeUPDATE()`

**Purpose**  
Executes the `UPDATE` query by filtering rows using a B+ Tree and updating values in-place.

**Process**
1. **Preparation**
   - Loads the target table from `tableCatalogue`.
   - Retrieves column indexes for the `WHERE` and `SET` columns.

2. **Index-Based Row Filtering**
   - Uses one of the following B+ Tree methods depending on the operator:
     - `searchLessThanRange()`
     - `searchkeyRange()`
     - `searchGreaterThanRange()`
   - Traverses leaf nodes to find rows matching the condition.

3. **Value Update**
   - Retrieves the relevant page using `bufferManager`.
   - Updates the target column with the specified value.
   - Writes the modified page back to disk.
   - Deletes the page from the temp buffer if it exists.

4. **Rebuild B+ Tree**
   - Clears the B+ Tree for the updated column.
   - Re-inserts updated values into the index using a cursor.

**Data Structures Updated**
- B+ Trees for the affected columns
- On-disk page storage (via `bufferManager`)

**Design Decisions**
- **Efficient Filtering**: B+ Trees are used to narrow down rows quickly based on condition.
- **In-Place Update**: Values are updated in the corresponding pages without recreating the table.
- **Index Rebuild**: Only the updated column's index is rebuilt to maintain efficiency and integrity.
- **Temp File Cleanup**: Ensures no stale pages are left in the temporary directory.

# DELETE Command Implementation 

This document explains the implementation of the `DELETE` operation in the database engine, which removes rows from a table based on a specified condition.

## Syntax

DELETE FROM table_name WHERE column_name bin_op int_literal

Where:
- `table_name`: Target table from which rows will be deleted.
- `column_name`: Column used in the filtering condition.
- `bin_op`: Binary operator among `<`, `>`, `<=`, `>=`, `==`, `!=`.
- `int_literal`: Integer value used for comparison.

---
## Components of Implementation

The `DELETE` command is implemented in three primary stages:

## 1. syntacticParseDELETE()

### Purpose
Validates the syntax of the `DELETE` query.

### Process

- Ensures token count is exactly 7 and checks the expected structure:  
  `DELETE FROM <table_name> WHERE <column_name1> <bin_op> <int_literal>`
- Parses:
  - Table name
  - Filter column
  - Binary operator (`<`, `>`, `<=`, `>=`, `==`, `!=`)
  - Integer literal for condition
- Validates:
  - Binary operator is one of the allowed operators.
  - Integer literal is a valid number using regular expressions.

### Data Structures Updated

- `parsedQuery.deleteRelationName`
- `parsedQuery.deleteFirstColumnName`
- `parsedQuery.deleteBinaryOperator`
- `parsedQuery.deleteIntLiteral`

### Errors Handled

- Incorrect token count or unexpected keyword positions
- Unsupported binary operator
- Non-integer literal

---

## 2. semanticParseDELETE()

### Purpose
Ensures that the referenced table and columns in the `DELETE` query exist in the catalog.

### Process

- Validates the existence of:
  - The table in the catalog
  - The column used in the `WHERE` clause

### Data Structures Checked

- `tableCatalogue` for table and column existence

### Errors Handled

- Non-existent table
- Non-existent column in the context of the specified table

---

## 3. executeDELETE()

### Purpose
Executes the `DELETE` query by removing rows that satisfy the specified condition and compacting the remaining rows.

### Process

#### Row Evaluation & Filtering

- Loads the table from `tableCatalogue`.
- Gets the index of the filter column.
- Iterates through all rows using a `Cursor`.
- Evaluates condition on each row:
  - If the row **does not satisfy** the condition:
    - Retains and rewrites the row in the compacted space.
  - If the row **satisfies** the condition:
    - It is marked for deletion and skipped during compaction.

#### Row Compaction

- After filtering:
  - Remaining rows are shifted to fill gaps.
  - Pages are rewritten to ensure compactness.

#### Cleanup

- Deletes empty pages using `bufferManager.deletePage()` and removes metadata.
- Updates:
  - `rowCount`
  - `blockCount`
  - `rowsPerBlockCount` for accurate representation

#### Index Rebuild

- Clears B+ Tree indexes for all columns.
- Rebuilds each column's index by re-inserting all remaining rows using a new `Cursor`.

### Data Structures Updated

- On-disk page storage (via `bufferManager`)
- `table->rowCount`
- `table->blockCount`
- `table->rowsPerBlockCount`
- All column-wise B+ Trees (`table->bptree[ind2]`)

### Design Decisions

- **In-Place Filtering and Compaction**: Rows are retained or deleted in the existing table structure without creating a new one.
- **Page Management**: Ensures that unused pages are removed to maintain disk efficiency.
- **Index Rebuilding**: All column indexes are cleared and rebuilt to maintain query integrity after deletions.
- **Safe Cleanup**: Frees up empty blocks and ensures no dangling pages remain in the temp directory.

## Index used: 

- B+ Tree is preferred over a primary index and a B Tree primarily due to its efficiency in range queries and its structure that enhances disk-based storage performance. Unlike a primary index that provides a single access point and is limited in flexibility, and a B Tree where data can be stored at internal nodes, the B+ Tree stores all actual data entries at the leaf level and maintains a linked list between leaves. This organization ensures that all data can be accessed sequentially and makes range-based queries faster and more efficient. Additionally, the internal nodes of a B+ Tree only store keys and serve purely as a navigation mechanism, which allows for higher fan-out and shallower trees, reducing disk I/O operations—a critical advantage in database systems.

- For delete we used primary index deleting because While updating btree, we have to change the indices in btree to accordingly, which takes a lot of time


---

## Assumptions:
- This codes might not work for generating empty tables.
- Bplus trees are not created for tables which are generated from phase 2.


---

## Contribution

- Rohan(2022101072) - Insert, Delete
- Bharath(2022101044) - Syntax parsing, search
- Ranjan(2023900028) - Report, Update


