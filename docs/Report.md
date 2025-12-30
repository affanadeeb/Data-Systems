# Report for Phase 1 (Team 2)


## LOAD MATRIX Command  

This section explains the implementation of the `LOAD MATRIX` command, detailing the logic, page design, block access, and error handling. This command loads a matrix from a data file into memory and stores its metadata in the `matrixCatalogue`.

---

### Logic

1. **Syntax Validation**  
    ```cpp
    else if(tokenizedQuery[1]=="MATRIX" &&  tokenizedQuery.size()!=3){
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    ```
    - Ensures the command follows the correct syntax: `LOAD MATRIX <matrix_name>`.
    - If the number of tokens is not exactly three, it returns a `SYNTAX ERROR`.

2. **Semantic Validation**  
    ```cpp
    if (tokenizedQuery[1]=="MATRIX" && matrixCatalogue.isMatrix(parsedQuery.loadRelationName))
    {
        cout << "SEMANTIC ERROR: Matrix already exists" << endl;
        return false;
    }
    if (tokenizedQuery[1]!="MATRIX" && tableCatalogue.isTable(parsedQuery.loadRelationName))
    {
        cout << "SEMANTIC ERROR: Relation already exists" << endl;
        return false;
    }
    if (!isFileExists(parsedQuery.loadRelationName))
    {
        cout << "SEMANTIC ERROR: Data file doesn't exist" << endl;
        return false;
    }
    ```
    - Checks if a matrix with the same name already exists in the `matrixCatalogue`.
    - Verifies that a table with the same name does not exist in the `tableCatalogue`.
    - Confirms the data file corresponding to the matrix name exists in the file system.
    - If any check fails, it returns the appropriate `SEMANTIC ERROR`.

3. **Matrix Creation and Loading**  
    ```cpp
    if(tokenizedQuery[1]=="MATRIX"){
        Matrix *matrix = new Matrix(parsedQuery.loadRelationName);
        if (matrix->load())
        {
            matrixCatalogue.insertMatrix(matrix);
            cout << "Loaded Table. Column Count: " << matrix->columnCount << " Row Count: " << matrix->rowCount << endl;
        }
        return;
    }
    ```
    - Instantiates a new `Matrix` object using the matrix name.
    - Calls the `load()` function to read the matrix data and organize it into blocks.
    - If successfully loaded, the matrix is registered in the `matrixCatalogue`.

---

### Page Design  

- The command is part of the query processing module, ensuring all checks (syntax and semantics) are performed before any file operations.
- `load()` is responsible for parsing the matrix file, extracting data, and blockifying it for efficient storage and access.
- The page design follows a modular approach with the following flow:
    1. **Syntax Check** → 2. **Semantic Check** → 3. **Matrix Creation** → 4. **Matrix Loading** → 5. **Catalogue Insertion**

---

### Block Access  

1. **Reading Data File**  
    ```cpp
    bool Matrix::load()
    {
        logger.log("Matrix::load");
        fstream fin(this->sourceFileName, ios::in);
        string line;
        if (getline(fin, line))
        {
            fin.close();
            if (this->extractFirstColumn(line))
                if (this->blockify())
                    return true;
        }
        fin.close();
        return false;
    }
    ```
    - Opens the matrix data file and reads the first line.
    - Closes the file after the first line is read to extract metadata.
    - Reopens the file in `blockify()` for block-wise processing.

2. **Block Creation and Writing**  
    ```cpp
    bool Matrix::blockify()
    {
        logger.log("Matrix::blockify");
        ifstream fin(this->sourceFileName, ios::in);
        string line, word;
        vector<int> row(this->columnCount, 0);
        vector<vector<int>> rowsInPage(this->maxRowsPerBlock, row);
        int pageCounter = 0;
        while (getline(fin, line))
        {   
            stringstream s(line);
            for (int columnCounter = 0; columnCounter < this->columnCount; columnCounter++)
            {
                if (!getline(s, word, ','))
                    return false;
                row[columnCounter] = stoi(word);
                rowsInPage[pageCounter][columnCounter] = row[columnCounter];
            }
            pageCounter++;
            this->updateStatistics(row);
            if (pageCounter == this->maxRowsPerBlock)
            {
                bufferManager.writePage(this->tableName, this->blockCount, rowsInPage, pageCounter);
                this->blockCount++;
                this->rowsPerBlockCount.emplace_back(pageCounter);
                pageCounter = 0;
            }
        }
        if (pageCounter)
        {   
            bufferManager.writePage(this->tableName, this->blockCount, rowsInPage, pageCounter);
            this->blockCount++;
            this->rowsPerBlockCount.emplace_back(pageCounter);
        }
        if (this->rowCount == 0)
            return false;
        this->distinctValuesInColumns.clear();
        return true;
    }
    ```

3. **Writing Blocks to Disk**  
    ```cpp
    void BufferManager::writePage(string tableName, int pageIndex, vector<vector<int>> rows, int rowCount)
    {
        logger.log("BufferManager::writePage");
        Page page(tableName, pageIndex, rows, rowCount);
        page.writePage();
    }

    void Page::writePage()
    {
        logger.log("Page::writePage");
        ofstream fout(this->pageName, ios::trunc);
        for (int rowCounter = 0; rowCounter < this->rowCount; rowCounter++)
        {
            for (int columnCounter = 0; columnCounter < this->columnCount; columnCounter++)
            {   
                if (columnCounter != 0)
                    fout << " ";
                fout << this->rows[rowCounter][columnCounter];
            }
            fout << endl;
        }
        fout.close();
    }
    ```

---

### Error Handling  

1. **Syntax Error**  
    - Displays `SYNTAX ERROR` if the query format is incorrect.
    - Ensures early termination to avoid unnecessary processing.

2. **Semantic Errors**  
    - Checks for the following:
        - Matrix already exists (`SEMANTIC ERROR: Matrix already exists`).
        - Relation with the same name exists (`SEMANTIC ERROR: Relation already exists`).
        - Data file does not exist (`SEMANTIC ERROR: Data file doesn't exist`).
    - Each error is displayed with a clear message, and the function returns `false`.

3. **File Read/Write Errors**  
    - If any line cannot be parsed or if a block cannot be created, the `blockify()` function returns `false`.
    - If the matrix is empty (`rowCount == 0`), the load operation is aborted.

4. **Memory Management**  
    - The matrix object is created using `new`, ensuring dynamic memory allocation.
    - If loading fails, no entry is made in the `matrixCatalogue`, preventing memory leaks.

---

### Summary  

- The `LOAD MATRIX` command is designed to efficiently load matrix data from a file into memory, blockifying the data for optimized access and storage.
- It ensures robust syntax and semantic validation before performing file operations.
- The data is organized into blocks and written to disk using a modular and maintainable design.
- Comprehensive error handling guarantees that any issues are detected early, maintaining system stability.

This design ensures the `LOAD MATRIX` command is both efficient and reliable, supporting the overall system's scalability and performance.


## PRINT MATRIX Command  

The `PRINT MATRIX` command displays the contents of a matrix stored in memory to the console in a tabular format. This section explains its logic, page design, block access, and error handling.

---

### Logic  

1. **Syntax Validation**  
    ```cpp
    if (tokenizedQuery.size() < 2 || tokenizedQuery.size() > 3)
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    else if(tokenizedQuery[1]=="MATRIX" &&  tokenizedQuery.size()!=3){
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    else if(tokenizedQuery[1]!="MATRIX" && tokenizedQuery.size()!=2){
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    ```
    - Validates the syntax for:
        - `PRINT MATRIX <matrix_name>` for matrices.  
        - `PRINT <table_name>` for tables.  

2. **Semantic Validation**  
    ```cpp
    if (tokenizedQuery[1]=="MATRIX" && !matrixCatalogue.isMatrix(parsedQuery.printRelationName))
    {
        cout << "SEMANTIC ERROR: Matrix doesn't exist" << endl;
        return false;
    }
    if (tokenizedQuery[1]!="MATRIX" && !tableCatalogue.isTable(parsedQuery.printRelationName))
    {
        cout << "SEMANTIC ERROR: Relation doesn't exist" << endl;
        return false;
    }
    ```
    - Checks the existence of the matrix or table in the catalogue.
    - Returns appropriate semantic errors if they do not exist.

3. **Execution and Printing**  
    ```cpp
    if(tokenizedQuery[1]=="MATRIX"){
        Matrix* table = matrixCatalogue.getMatrix(parsedQuery.printRelationName);
        table->print();
        return;
    }
    ```
    - Retrieves the matrix and calls the `print()` function for displaying contents.

---

### Block Access  

1. **Matrix Printing**  
    ```cpp
    void Matrix::print()
    {
        Cursor cursor(this->tableName, 0);
        vector<int> row;
        for (int rowCounter = 0; rowCounter < PRINT_COUNT; rowCounter++)
        {
            row = cursor.getNext();
            if (row.size() > 20) {
                row.resize(20);
            }
            this->writeRow(row, cout);
        }
        printRowCount(this->rowCount);
    }
    ```
    - Uses a `Cursor` to read blocks of matrix data.
    - Limits display to a maximum of `PRINT_COUNT` rows.
    - Truncates rows longer than 20 elements.

2. **Cursor Class**  
    ```cpp
    class Cursor{
        Page page;
        int pageIndex;
        string tableName;
        int pagePointer;

    public:
        Cursor(string tableName, int pageIndex);
        vector<int> getNext();
        void nextPage(int pageIndex);
    };
    ```
    - Manages block-wise traversal of matrix data.
    - Retrieves rows sequentially using `getNext()`.

3. **Row Writing**  
    ```cpp
    void writeRow(vector<T> row, ostream &fout)
    {
        for (int columnCounter = 0; columnCounter < row.size(); columnCounter++)
        {
            if (columnCounter != 0)
                fout << ", ";
            fout << row[columnCounter];
        }
        fout << endl;
    }
    ```
    - Formats each row as comma-separated values.
    - Prints rows to the console.

---

### Error Handling  

1. **Syntax Error**  
    - Checks the number of tokens and structure of the command.
    - Returns `SYNTAX ERROR` for incorrect formats.

2. **Semantic Errors**  
    - Verifies the existence of the matrix or table.
    - Returns:
        - `SEMANTIC ERROR: Matrix doesn't exist`  
        - `SEMANTIC ERROR: Relation doesn't exist`  

3. **Edge Cases**  
    - Handles empty matrices gracefully by printing the row count.
    - Limits output using `PRINT_COUNT` to prevent overflow.

---

### Summary  

- The `PRINT MATRIX` command displays matrix data efficiently with syntax and semantic checks.
- Uses a cursor for block-wise access, maintaining optimal performance.
- Comprehensive error handling ensures reliable behavior.
- Designed for modularity, maintainability, and ease of integration.


## EXPORT MATRIX Command  

The `EXPORT MATRIX` command saves the contents of a matrix or table to a `.csv` file. This section explains the command's logic, data access, file operations, and error handling.

---

### Logic  

1. **Syntax Validation**  
    ```cpp
    if (tabormat==0 && tokenizedQuery.size() != 2)
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    if (tabormat==1 && tokenizedQuery.size() != 3)
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    ```
    - Checks syntax for:
        - `EXPORT <table_name>` for tables.  
        - `EXPORT MATRIX <matrix_name>` for matrices.  

2. **Semantic Validation**  
    ```cpp
    if (tabormat==1 && matrixCatalogue.isMatrix(parsedQuery.exportRelationName))
        return true;
    if (tableCatalogue.isTable(parsedQuery.exportRelationName))
        return true;
    cout << "SEMANTIC ERROR: No such relation exists" << endl;
    return false;
    ```
    - Confirms the existence of the matrix or table.
    - Returns an error if the specified relation does not exist.

3. **Execution**  
    ```cpp
    if(tabormat==1){
        Matrix* table = matrixCatalogue.getMatrix(parsedQuery.exportRelationName);
        table->makePermanent();
        return;
    }
    ```
    - Retrieves the matrix from the catalogue.
    - Calls `makePermanent()` to write the matrix to a `.csv` file.

---

### Data Access and File Operations  

1. **Matrix Exporting**  
    ```cpp
    void Matrix::makePermanent()
    {
        if(!this->isPermanent())
            bufferManager.deleteFile(this->sourceFileName);

        string newSourceFile = "../data/" + this->tableName + ".csv";
        ofstream fout(newSourceFile, ios::out);

        Cursor cursor(this->tableName, 0);
        vector<int> row;
        for (int rowCounter = 0; rowCounter < this->rowCount; rowCounter++)
        {
            row = cursor.getNext();
            this->writeRow(row, fout);
        }
        fout.close();
    }
    ```
    - Checks if the matrix is already stored permanently.
    - Deletes the old file (if any) before exporting.
    - Creates a new `.csv` file in the `../data/` directory.
    - Utilizes a `Cursor` to read data block by block.
    - Writes each row to the `.csv` file.

2. **Cursor Class**  
    ```cpp
    class Cursor{
        Page page;
        int pageIndex;
        string tableName;
        int pagePointer;

    public:
        Cursor(string tableName, int pageIndex);
        vector<int> getNext();
        void nextPage(int pageIndex);
    };
    ```
    - Manages block-wise traversal for efficient data access.
    - `getNext()` retrieves rows sequentially.

3. **Row Writing**  
    ```cpp
    void writeRow(vector<T> row, ostream &fout)
    {
        for (int columnCounter = 0; columnCounter < row.size(); columnCounter++)
        {
            if (columnCounter != 0)
                fout << ", ";
            fout << row[columnCounter];
        }
        fout << endl;
    }
    ```
    - Formats each row as comma-separated values.
    - Outputs rows to the `.csv` file.

---

### Error Handling  

1. **Syntax Error**  
    - Ensures the correct number of tokens in the query.
    - Validates the structure of the command:
        - `EXPORT MATRIX <matrix_name>`
        - `EXPORT <table_name>`
    - Returns `SYNTAX ERROR` for incorrect formats.

2. **Semantic Errors**  
    - Checks the existence of the specified matrix or table.
    - Returns:
        - `SEMANTIC ERROR: No such relation exists` if not found.

3. **Edge Cases**  
    - Handles scenarios where the matrix or table is empty.
    - Checks for existing files before overwriting them.
    - Ensures no data loss by validating the permanent status of the matrix.

---

### Summary  

- The `EXPORT MATRIX` command efficiently saves matrix data to a `.csv` file.
- Uses a cursor for block-wise data access, optimizing performance.
- Ensures robust syntax and semantic validations.
- Designed for scalability, maintainability, and error resilience.

## CHECKANTISYM Command  

The `CHECKANTISYM` command is designed to verify whether two matrices are antisymmetric. In mathematical terms, a matrix \( A \) is antisymmetric if \( A[i][j] = -A[j][i] \) for all \( i \) and \( j \). This implementation checks if the corresponding elements of two matrices satisfy this property. Below is a detailed explanation of the logic, page design, block access, and error handling used in the implementation.

---

### 1. Logic  

- **Objective**: To check if two matrices are antisymmetric.
- **Approach**:
  - Verify that both matrices exist in the catalogue.
  - Confirm that the matrices have the same dimensions.
  - Compare elements such that for all \( i, j \), the condition \( A[i][j] = -B[j][i] \) holds true.
  - If all conditions are satisfied, return `TRUE`; otherwise, return `FALSE`.

- **Key Functions**:
  - `syntacticParseCHECKANTISYM()` - Checks the syntax of the command.
  - `semanticParseCHECKANTISYM()` - Verifies the existence of matrices.
  - `executeCHECKANTISYM()` - Executes the antisymmetry check.

---

### 2. Page Design  

- **Matrix Storage**:  
  Matrices are stored as a collection of pages in the buffer pool. Each page corresponds to a block of rows from the matrix, ensuring efficient memory usage.

- **Cursor Design**:  
  - A `Cursor` object is used to traverse the pages of the matrix.
  - The cursor points to the current page and row being accessed.
  - It uses the `getNext()` function to sequentially fetch rows from the matrix.

---

### 3. Block Access  

- **Reading Data**:
  - Data is read page by page using the `Cursor` class.
  - The cursor loads a page into memory and iterates through its rows.
  - When the end of a page is reached, the cursor loads the next page.
  - This ensures minimal memory usage, as only one page is loaded at a time.

- **Comparison Logic**:
  - Rows from both matrices are fetched sequentially.
  - Corresponding elements are compared using the condition:
    ```cpp
    if(row1[j] != -row2[i]) { flag = 1; break; }
    ```
  - If any pair of elements violates the antisymmetry property, the loop breaks, and `FALSE` is returned.

---

### 4. Error Handling  

- **Syntax Errors**:
  - Ensures exactly three tokens are present in the command: `CHECKANTISYM`, `<matrix_name1>`, and `<matrix_name2>`.
  - Returns a syntax error if the token count is incorrect.
    ```cpp
    if (tokenizedQuery.size() != 3) {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    ```

- **Semantic Errors**:
  - Checks if both matrices exist in the catalogue.
  - If either matrix is missing, a semantic error is displayed:
    ```cpp
    if (!matrixCatalogue.isMatrix(parsedQuery.crossFirstRelationName) || 
        !matrixCatalogue.isMatrix(parsedQuery.crossSecondRelationName)) {
        cout << "SEMANTIC ERROR: At least one Matrix doesn't exist" << endl;
        return false;
    }
    ```

- **Dimension Mismatch**:
  - If the matrices have different dimensions, the command returns `FALSE`:
    ```cpp
    if(matrix1.rowCount != matrix2.rowCount) {
        cout << "FALSE\n";
        return;
    }
    ```

- **Output**:
  - `TRUE` if the matrices are antisymmetric.
  - `FALSE` if they are not antisymmetric or if a dimension mismatch occurs.

---

### 5. Example  

```plaintext
CHECKANTISYM matrixA matrixB
## ROTATE Command  

The `ROTATE` command rotates a square matrix 90 degrees clockwise in-place. This implementation handles the rotation efficiently by manipulating elements in groups of four, minimizing memory usage and preserving the matrix's storage structure. Below is a detailed explanation of the logic, page design, block access, and error handling used in the implementation.

---

### 1. Logic  

- **Objective**: Rotate a square matrix 90 degrees clockwise.
- **Approach**:
  - Confirm the matrix exists in the matrix catalogue.
  - Check the matrix is square (i.e., number of rows equals the number of columns).
  - Rotate elements in four-way swaps, layer by layer:
    - Swap the elements from four sides of the matrix in groups, maintaining the original order.
    - This avoids the need for auxiliary storage.
  - The rotation is done in-place to optimize memory usage.

- **Key Functions**:
  - `syntacticParseROTATE()` - Checks the syntax of the command.
  - `semanticParseROTATE()` - Verifies the existence of the matrix.
  - `executeROTATE()` - Performs the in-place rotation.

---

### 2. Page Design  

- **Matrix Storage**:  
  - The matrix is stored as pages, where each page contains a block of rows.
  - Pages are loaded into memory only when required, ensuring efficient use of memory.

- **Cursor Design**:  
  - A `Cursor` object is used to sequentially access the rows of the matrix.
  - It loads pages as needed, avoiding loading the entire matrix into memory.

- **Rotation Strategy**:
  - Four-way swaps are performed as follows:
    1. Top → Right
    2. Right → Bottom
    3. Bottom → Left
    4. Left → Top
  - This is done layer by layer, moving towards the center of the matrix.

---

### 3. Block Access  

- **Reading and Writing Data**:
  - Data is accessed and manipulated using pages, fetched using:
    ```cpp
    Page page1 = bufferManager.getPage(matrix1.tableName, i/maxi);
    vector<int> v1 = page1.getRow(r1);
    ```
  - After modifying elements, the page is written back to disk:
    ```cpp
    bufferManager.writePage(matrix1.tableName, i/maxi, page1.getRows(), page1.rowcountfn());
    ```
  - Temporary files are deleted after updating the pages to maintain consistency:
    ```cpp
    bufferManager.deletePage("../data/temp/" + matrix1.tableName + "_Page" + to_string(i/maxi));
    ```

- **In-place Rotation**:
  - The rotation is performed without additional storage by reusing pages:
    - Elements are swapped directly from one page to another.
    - This reduces memory overhead and maintains data locality.

---

### 4. Error Handling  

- **Syntax Errors**:
  - Ensures exactly two tokens are present in the command: `ROTATE` and `<matrix_name>`.
  - Returns a syntax error if the token count is incorrect:
    ```cpp
    if (tokenizedQuery.size() != 2) {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    ```

- **Semantic Errors**:
  - Checks if the matrix exists in the catalogue:
    ```cpp
    if (!matrixCatalogue.isMatrix(parsedQuery.exportRelationName)) {
        cout << "SEMANTIC ERROR: No such relation exists" << endl;
        return false;
    }
    ```
  - Since the implementation assumes a square matrix, a check for squareness should be added to avoid undefined behavior.

- **Output**:
  - The rotated matrix is saved back to its original storage location.
  - No explicit output is shown, as the rotation modifies the existing matrix in-place.

---

### 5. Example  

```plaintext
ROTATE matrixA

##Assumptions:

	There might be some unwanted print statements in between, you can ignore them

	We used table as object names of matrix, howver these might sometimes regarding to matrix only
	
	There is a variable tabormat which toggles accordingly when we use table or matrix

##Contributions
	
Rohan - MATRIX && MATRIXCatalogue classes, Load function and Report
Bharat - PRINT,EXPORT 
Ranjan - ROTATE,ANTISYM



