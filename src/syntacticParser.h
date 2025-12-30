#include "tableCatalogue.h"
#include "matrixCatalogue.h"
using namespace std;

enum QueryType
{
    CLEAR,
    CROSS,
    DISTINCT,
    EXPORT,
    INDEX,
    JOIN,
    LIST,
    LOAD,
    PRINT,
    PROJECTION,
    RENAME,
    SELECTION,
    SORT,
    SOURCE,
    ROTATE,
    CROSSTRANSPOSE,
    CHECKANTISYM,
    ORDER,
    GROUP,
    SEARCH,
    INSERT,
    UPDATE,
    DELETE,
    UNDETERMINED
};

enum BinaryOperator
{
    LESS_THAN,
    GREATER_THAN,
    LEQ,
    GEQ,
    EQUAL,
    NOT_EQUAL,
    NO_BINOP_CLAUSE
};

enum SortingStrategy
{
    ASC,
    DESC,
    NO_SORT_CLAUSE
};

enum SelectType
{
    COLUMN,
    INT_LITERAL,
    NO_SELECT_CLAUSE
};

enum AggregationType
{
    MAX,
    MIN,
    COUNT,
    SUM,
    AVG,
    NO_AGGREGATE_CLAUSE
};

class ParsedQuery
{

public:
    QueryType queryType = UNDETERMINED;

    string clearRelationName = "";

    string crossResultRelationName = "";
    string crossFirstRelationName = "";
    string crossSecondRelationName = "";
    
    string distinctResultRelationName = "";
    string distinctRelationName = "";

    string exportRelationName = "";

    IndexingStrategy indexingStrategy = NOTHING;
    string indexColumnName = "";
    string indexRelationName = "";

    BinaryOperator joinBinaryOperator = NO_BINOP_CLAUSE;
    string joinResultRelationName = "";
    string joinFirstRelationName = "";
    string joinSecondRelationName = "";
    string joinFirstColumnName = "";
    string joinSecondColumnName = "";

    string loadRelationName = "";

    string printRelationName = "";

    string projectionResultRelationName = "";
    vector<string> projectionColumnList;
    string projectionRelationName = "";

    string renameFromColumnName = "";
    string renameToColumnName = "";
    string renameRelationName = "";

    SelectType selectType = NO_SELECT_CLAUSE;
    BinaryOperator selectionBinaryOperator = NO_BINOP_CLAUSE;
    string selectionResultRelationName = "";
    string selectionRelationName = "";
    string selectionFirstColumnName = "";
    string selectionSecondColumnName = "";
    int selectionIntLiteral = 0;

    SortingStrategy sortingStrategy = NO_SORT_CLAUSE;
    string sortResultRelationName = "";
    string sortColumnName = "";
    string sortRelationName = "";
    vector<string> sortColumns;
    vector<SortingStrategy> sortStrategy;

    string orderResultRelationName = "";
    string orderRelationName = "";
    string orderColumnName = "";

    BinaryOperator groupBinaryOperator = NO_BINOP_CLAUSE;
    AggregationType groupAggregateType1 = NO_AGGREGATE_CLAUSE;
    AggregationType groupAggregateType2 = NO_AGGREGATE_CLAUSE;
    string groupResultRelationName = "";
    string groupRelationName = "";
    string groupColumn1Name = "";
    string groupColumn2Name = "";
    string groupColumn3Name = "";

    BinaryOperator searchBinaryOperator = NO_BINOP_CLAUSE;
    string searchResultRelationName = "";
    string searchRelationName = "";
    string searchFirstColumnName = "";
    int searchIntLiteral = 0;

    BinaryOperator updateBinaryOperator = NO_BINOP_CLAUSE;
    string updateRelationName = "";
    string updateFirstColumnName = "";
    string updateLastColumnName = "";
    int updateIntLiteral = 0;
    int updatevalue=0;

    BinaryOperator deleteBinaryOperator = NO_BINOP_CLAUSE;
    string deleteRelationName = "";
    string deleteFirstColumnName = "";
    int deleteIntLiteral = 0;

    string sourceFileName = "";

    string insertRelationName = "";
    vector<string> insertColumnNames;
    vector<int> insertValues;

    ParsedQuery();
    void clear();
};

bool syntacticParse();
bool syntacticParseCLEAR();
bool syntacticParseCROSS();
bool syntacticParseDISTINCT();
bool syntacticParseEXPORT();
bool syntacticParseINDEX();
bool syntacticParseJOIN();
bool syntacticParseLIST();
bool syntacticParseLOAD();
bool syntacticParsePRINT();
bool syntacticParsePROJECTION();
bool syntacticParseRENAME();
bool syntacticParseSELECTION();
bool syntacticParseSORT();
bool syntacticParseSOURCE();
bool syntacticParseROTATE();
bool syntacticParseCROSSTRANSPOSE();
bool syntacticParseCHECKANTISYM();
bool syntacticParseORDER();
bool syntacticParseGROUP();
bool syntacticParseSEARCH();
bool syntacticParseINSERT();
bool syntacticParseUPDATE();
bool syntacticParseDELETE();
bool isFileExists(string tableName);
bool isQueryFile(string fileName);

