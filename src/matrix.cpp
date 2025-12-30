#include "global.h"

/**
 * @brief Construct a new Matrix:: Matrix object
 *
 */
Matrix::Matrix()
{
    logger.log("Matrix::Matrix");
}

/**
 * @brief Construct a new Table:: Table object used in the case where the data
 * file is available and LOAD command has been called. This command should be
 * followed by calling the load function;
 *
 * @param tableName 
 */
Matrix::Matrix(string tableName)
{
    logger.log("Matrix::Matrix");
    this->sourceFileName = "../data/" + tableName + ".csv";
    this->tableName = tableName;
}


/**
 * @brief The load function is used when the LOAD command is encountered. It
 * reads data from the source file, splits it into blocks and updates table
 * statistics.
 *
 * @return true if the table has been successfully loaded 
 * @return false if an error occurred 
 */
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



/**
 * @brief This function splits all the rows and stores them in multiple files of
 * one block size. 
 *
 * @return true if successfully blockified
 * @return false otherwise
 */
bool Matrix::blockify()
{
    logger.log("Matrix::blockify");
    ifstream fin(this->sourceFileName, ios::in);
    string line, word;
    vector<int> row(this->columnCount, 0);
    vector<vector<int>> rowsInPage(this->maxRowsPerBlock, row);
    int pageCounter = 0;
    unordered_set<int> dummy;
    dummy.clear();
    this->distinctValuesInColumns.assign(this->columnCount, dummy);
    this->distinctValuesPerColumnCount.assign(this->columnCount, 0);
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
        pageCounter = 0;
    }

    if (this->rowCount == 0)
        return false;
    this->distinctValuesInColumns.clear();
    return true;
}

/**
 * @brief Given a row of values, this function will update the statistics it
 * stores i.e. it updates the number of rows that are present in the column and
 * the number of distinct values present in each column. These statistics are to
 * be used during optimisation.
 *
 * @param row 
 */
void Matrix::updateStatistics(vector<int> row)
{
    this->rowCount++;
    for (int columnCounter = 0; columnCounter < this->columnCount; columnCounter++)
    {
        if (!this->distinctValuesInColumns[columnCounter].count(row[columnCounter]))
        {
            this->distinctValuesInColumns[columnCounter].insert(row[columnCounter]);
            this->distinctValuesPerColumnCount[columnCounter]++;
        }
    }
}




/**
 * @brief Function prints the first few rows of the table. If the table contains
 * more rows than PRINT_COUNT, exactly PRINT_COUNT rows are printed, else all
 * the rows are printed.
 *
 */
void Matrix::print()
{
    logger.log("Matrix::print");
    uint count = min((long long)PRINT_COUNT, this->rowCount);

    //print headings

    Cursor cursor(this->tableName, 0);
    vector<int> row;
    for (int rowCounter = 0; rowCounter < count; rowCounter++)
    {
        row = cursor.getNext();
        if (row.size() > 20) {
        row.resize(20);
    }
        this->writeRow(row, cout);
    }
    printRowCount(this->rowCount);
}



/**
 * @brief This function returns one row of the table using the cursor object. It
 * returns an empty row is all rows have been read.
 *
 * @param cursor 
 * @return vector<int> 
 */
void Matrix::getNextPage(Cursor *cursor)
{
    logger.log("Matrix::getNext");

        if (cursor->pageIndex < this->blockCount - 1)
        {
            cursor->nextPage(cursor->pageIndex+1);
        }
}



/**
 * @brief called when EXPORT command is invoked to move source file to "data"
 * folder.
 *
 */
void Matrix::makePermanent()
{
    logger.log("Matrix::makePermanent");
    if(!this->isPermanent())
        bufferManager.deleteFile(this->sourceFileName);
    string newSourceFile = "../data/" + this->tableName + ".csv";
    ofstream fout(newSourceFile, ios::out);

    //print headings

    Cursor cursor(this->tableName, 0);
    vector<int> row;
    for (int rowCounter = 0; rowCounter < this->rowCount; rowCounter++)
    {
        row = cursor.getNext();
        this->writeRow(row, fout);
    }
    fout.close();
}
/**
 * @brief Function extracts column names from the header line of the .csv data
 * file. 
 *
 * @param line 
 * @return true if column names successfully extracted (i.e. no column name
 * repeats)
 * @return false otherwise
 */
bool Matrix::extractFirstColumn(string firstLine)
{
    logger.log("Table::extractColumnNames");
    unordered_set<string> columnNames;
    string word;
    stringstream s(firstLine);
    while (getline(s, word, ','))
    {
            this->columnCount +=1;
    }

    this->maxRowsPerBlock = (uint)((BLOCK_SIZE * 1000) / (sizeof(int) * this->columnCount));
    return true;
}



void Matrix::rotate() {
    
    logger.log("Matrix::ROTATE");

    if (this->rowCount != this->columnCount) {
        cout << "Matrix is not square matrix hence cannot rotate the Matrix." << endl;
        return;
    }

    int n = this->rowCount; // Matrix dimension

    // Calculates Number of blocks needed for the matrix
    int numBlocks = this->blockCount;


    // Allocate two additional temporary blocks for intermediate storage

    vector<vector<int>> tempBlock1(this->maxRowsPerBlock, vector<int>(this->columnCount, 0));
    vector<vector<int>> tempBlock2(this->maxRowsPerBlock, vector<int>(this->columnCount, 0));

    // Iterate throughs layers of the matrix

    for (int layer = 0; layer < n / 2; ++layer) {
        int first = layer;
        int last = n - 1 - layer;

        for (int i = first; i < last; ++i) {
            int offset = i - first;

            // Save top element to tempBlock1
            readElement(first, i, tempBlock1);

            // Left -> Top
            readElement(last - offset, first, tempBlock2);
            writeElement(first, i, tempBlock2);

            // Bottom -> Left
            readElement(last, last - offset, tempBlock2);
            writeElement(last - offset, first, tempBlock2);

            // Right -> Bottom
            readElement(i, last, tempBlock2);
            writeElement(last, last - offset, tempBlock2);

            // Top -> Right
            writeElement(i, last, tempBlock1);
        }
    }
    
}

/**
 * @brief Reads an element from the matrix at the given row and column.
 * @param row The row index.
 * @param col The column index.
 * @param tempBlock The temporary block to store the element.
 */
void Matrix::readElement(int row, int col, vector<vector<int>>& tempBlock) {
 /*
    int blockIndex = row / this->maxRowsPerBlock;
    int rowIndexInBlock = row % this->maxRowsPerBlock;

    Page page = bufferManager.getPage(this->tableName, blockIndex);
    vector<vector<int>> data = page.getMatrixRows();
    tempBlock[0][0] = data[rowIndexInBlock][col]; // Store the element in the top-left of the temp block
    page.close();
    
     */
}

/**
 * @brief Writes an element to the matrix at the given row and column.
 * @param row The row index.
 * @param col The column index.
 * @param tempBlock The temporary block containing the element to write.
 */
 

void Matrix::writeElement(int row, int col, vector<vector<int>>& tempBlock) 
{

 /*
    int blockIndex = row / this->maxRowsPerBlock;
    int rowIndexInBlock = row % this->maxRowsPerBlock;

    Page page = bufferManager.getPage(this->tableName, blockIndex);
    vector<vector<int>> data = page.getMatrixRows();
    data[rowIndexInBlock][col] = tempBlock[0][0]; // Retrieve the element from the top-left of the temp block
    page.setMatrixRows(data);
    page.close();
    */
}

/**
 * @brief Function to check if table is already exported
 *
 * @return true if exported
 * @return false otherwise
 */
bool Matrix::isPermanent()
{
    logger.log("Matrix::isPermanent");
    if (this->sourceFileName == "../data/" + this->tableName + ".csv")
    return true;
    return false;
}

/**
 * @brief The unload function removes the table from the database by deleting
 * all temporary files created as part of this table
 *
 */
void Matrix::unload(){
    logger.log("Matrix::~unload");
    for (int pageCounter = 0; pageCounter < this->blockCount; pageCounter++)
        bufferManager.deleteFile(this->tableName, pageCounter);
    if (!isPermanent())
        bufferManager.deleteFile(this->sourceFileName);
}

/**
 * @brief Function that returns a cursor that reads rows from this Matrix
 * 
 * @return Cursor 
 */
Cursor Matrix::getCursor()
{
    logger.log("Matrix::getCursor");
    Cursor cursor(this->tableName, 0);
    return cursor;
}



