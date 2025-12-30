#include"global.h"
/**
 * @brief File contains method to process GROUP BY commands.
 * 
 * syntax:
 * R <- GROUP BY attribute1 FROM table HAVING 〈Aggregate_Func1(attribute2)〉 bin_op attribute_value RETURN Aggregate_Func2(attribute3)
 * 0  1  2    3    4         5    6      7         8             9           10      11             12          13         14
 * binary operators allowed are: ==, <, <=, >, >=.
 * aggregate functions can be: MAX, MIN, COUNT, SUM, AVG.
 */
int o1;
bool syntacticParseGROUP(){
    logger.log("syntacticParseGROUP");
    if(tokenizedQuery.size()!= 15 || tokenizedQuery[3] != "BY" || tokenizedQuery[5] != "FROM" || tokenizedQuery[7] != "HAVING" || tokenizedQuery[12] != "RETURN"){
        cout<<"SYNTAX ERROR"<<endl;
        return false;
    }
    parsedQuery.queryType = GROUP;
    parsedQuery.groupResultRelationName = tokenizedQuery[0];
    parsedQuery.groupRelationName = tokenizedQuery[6];
    parsedQuery.groupColumn1Name = tokenizedQuery[4];
    parsedQuery.groupColumn2Name = tokenizedQuery[9];
    parsedQuery.groupColumn3Name = tokenizedQuery[14];


    string aggregateFunction1 = tokenizedQuery[8];
    
    if(aggregateFunction1 == "MAX")
        parsedQuery.groupAggregateType1 = MAX;
    else if(aggregateFunction1 == "MIN")
        parsedQuery.groupAggregateType1 = MIN;
    else if(aggregateFunction1 == "COUNT")
        parsedQuery.groupAggregateType1 = COUNT;
    else if(aggregateFunction1 == "SUM")
        parsedQuery.groupAggregateType1 = SUM;
    else if(aggregateFunction1 == "AVG")
        parsedQuery.groupAggregateType1 = AVG;
    else{
        cout<<"SYNTAX ERROR"<<endl;
        return false;
    }
    
    string aggregateFunction2 = tokenizedQuery[13];

    if(aggregateFunction2 == "MAX")
        parsedQuery.groupAggregateType2 = MAX;
    else if(aggregateFunction2 == "MIN")
    parsedQuery.groupAggregateType2 = MIN;
    else if(aggregateFunction2 == "COUNT")
    parsedQuery.groupAggregateType2 = COUNT;
    else if(aggregateFunction2 == "SUM")
    parsedQuery.groupAggregateType2 = SUM;
    else if(aggregateFunction2 == "AVG")
    parsedQuery.groupAggregateType2 = AVG;
    else{
        cout<<"SYNTAX ERROR"<<endl;
        return false;
    }

    string binaryOperator = tokenizedQuery[10];

    if(binaryOperator == "==")
        parsedQuery.groupBinaryOperator = EQUAL;
    else if(binaryOperator == "<")
        parsedQuery.groupBinaryOperator = LESS_THAN;
    else if(binaryOperator == "<=")
        parsedQuery.groupBinaryOperator = LEQ;
    else if(binaryOperator == ">")
        parsedQuery.groupBinaryOperator = GREATER_THAN;
    else if(binaryOperator == ">=")
        parsedQuery.groupBinaryOperator = GEQ;
    else{
        cout<<"SYNTAX ERROR"<<endl;
        return false;
    }
    o1=stoi(tokenizedQuery[11]);
    return true;
}

bool semanticParseGROUP(){
    logger.log("semanticParseGROUP");

    if(tableCatalogue.isTable(parsedQuery.groupResultRelationName)){
        cout<<"SEMANTIC ERROR: Resultant relation already exists"<<endl;
        return false;
    }

    if(!tableCatalogue.isTable(parsedQuery.groupRelationName)){
        cout<<"SEMANTIC ERROR: Relation doesn't exist"<<endl;
        return false;
    }

    if(!tableCatalogue.isColumnFromTable(parsedQuery.groupColumn1Name, parsedQuery.groupRelationName)){
        cout<<"SEMANTIC ERROR: Column doesn't exist in relation"<<endl;
        return false;
    }

    if(!tableCatalogue.isColumnFromTable(parsedQuery.groupColumn2Name, parsedQuery.groupRelationName)){
        cout<<"SEMANTIC ERROR: Column doesn't exist in relation"<<endl;
        return false;
    }

    if(!tableCatalogue.isColumnFromTable(parsedQuery.groupColumn3Name, parsedQuery.groupRelationName)){
        cout<<"SEMANTIC ERROR: Column doesn't exist in relation"<<endl;
        return false;
    }

    return true;
}
int colindg;
static bool groupComparator(vector<int> a, vector<int> b) {
        return a[colindg] < b[colindg];
}
struct groupComparator1 {
    bool operator()(const pair<vector<int>,int>& a, const pair<vector<int>,int>& b) const {
            return a.first[colindg] > b.first[colindg];  // Min-heap for ASC
    }
};
class Prop{
    public:
        long long int id;
        long long int sum;
        long long int count;
        long long int avg;
        long long int min;
        long long int max;
        long long int sum1;
        long long int count1;
        long long int avg1;
        long long int min1;
        long long int max1;
    public:
        Prop(long int z,long long int k,long long int k2) : 
            id(z), sum(k), count(1), avg(k), min(k), max(k),
            sum1(k2), count1(1), avg1(k2), min1(k2), max1(k2) {} ;
};
void executeGROUP(){
    logger.log("executeGROUP");
    Table* table = tableCatalogue.getTable(parsedQuery.groupRelationName);
    Table *sortedTable = new Table("TABLETEMP", table->columns);
    Cursor cursor = table->getCursor();
    vector<int> row = cursor.getNext();
    while (!row.empty()) {
        sortedTable->writeRow(row);
        row = cursor.getNext();
    }
    sortedTable->blockify();
    tableCatalogue.insertTable(sortedTable);
    colindg=sortedTable->getColumnIndex(parsedQuery.groupColumn1Name);
    int colindg2=sortedTable->getColumnIndex(parsedQuery.groupColumn2Name);
    int colindg3=sortedTable->getColumnIndex(parsedQuery.groupColumn3Name);
    Table *groupTable = new Table(parsedQuery.groupResultRelationName,{table->columns[colindg],tokenizedQuery[13]+table->columns[colindg3]});
    Cursor cursor1=sortedTable->getCursor();
    int ind=0;
    int count=0;
    vector<vector<int>> v;
    int pg=0;
    while(true){
        vector<int> row1=cursor1.getNext();
        if(row1.empty()){
            break;
        }
        count++;
        v.push_back(row1);
        if(count==sortedTable->maxRowsPerBlock){
            sort(v.begin(),v.end(),groupComparator);
            bufferManager.writePage(sortedTable->tableName, pg, v, count);
            bufferManager.deletePage("../data/temp/"+sortedTable->tableName + "_Page" + to_string(pg));
            v.clear();
            count=0;
            pg+=1;
        }
    }
    if (v.size() > 0) {
        sort(v.begin(), v.end(), groupComparator);
        bufferManager.writePage(sortedTable->tableName, pg, v, count);
        bufferManager.deletePage("../data/temp/"+sortedTable->tableName + "_Page" + to_string(pg));
        count = 0;
        v.clear();
        pg+=1;
    }
    int mergiters = ceil(log((int)sortedTable->blockCount) / log(9));
    // // K-way merge




    int K = 9;
    for(int i1=1;i1<=mergiters;i1++){
    count=0;
    int pg1=0;
    int sz=pow(K,i1);
    int nsz=sz/K;

    for(int i2=0;i2<pg;i2+=sz){
    vector<Cursor> pageCursor;
    map<int,int> arr;
    for(int i=i2;i<min(i2+sz,pg);i+=nsz){
        pageCursor.push_back(Cursor(sortedTable->tableName,i));
        arr[i]=0;
    }
    priority_queue<pair<vector<int>,int>,vector<pair<vector<int>,int>>,groupComparator1> pq;
    vector<vector<int>> v1;
    for(int i=0;i<pageCursor.size();i++){
        pq.push({pageCursor[i].getNext(),i});
    }
    while(!pq.empty()){
        pair<vector<int>,int> pp=pq.top();
        pq.pop();
        arr[pp.second]+=1;
        v1.push_back(pp.first);
        count++;
        if(count==sortedTable->maxRowsPerBlock){
            ofstream fout("../data/temp/"+sortedTable->tableName+"_Temporary_"+to_string(pg1), ios::trunc);
            for (int rowCounter = 0; rowCounter < v1.size(); rowCounter++)
            {
                for (int columnCounter = 0; columnCounter < v1[rowCounter].size(); columnCounter++)
                {   if (columnCounter != 0)
                        fout << " ";
                    fout << v1[rowCounter][columnCounter];
                }
                fout << endl;
            }
            fout.close();
            count=0;
            pg1+=1;
            v1.clear();
        }


        if(arr[pp.second]!=(nsz)*sortedTable->maxRowsPerBlock){
            vector<int> row1=pageCursor[pp.second].getNext();
            if(!row1.empty()){
            pq.push({row1,pp.second});}
        }
    }
    if(v1.size()>0){
    ofstream fout("../data/temp/"+sortedTable->tableName+"_Temporary_"+to_string(pg1), ios::trunc);
            for (int rowCounter = 0; rowCounter < v1.size(); rowCounter++)
            {
                for (int columnCounter = 0; columnCounter < v1[rowCounter].size(); columnCounter++)
                {   if (columnCounter != 0)
                        fout << " ";
                    fout << v1[rowCounter][columnCounter];
                }
                fout << endl;
            }
            fout.close();
            count=0;
            pg1+=1;
            v1.clear();
        }
        for(int i=i2;i<pg1;i++){
            std::string temp_file ="../data/temp/"+ sortedTable->tableName+"_Temporary_"+to_string(i);
            std::string destination_file = "../data/temp/"+sortedTable->tableName+"_Page"+to_string(i);

            // Delete the destination file if it exists
            if (std::filesystem::exists(destination_file)) {
                std::filesystem::remove(destination_file);
            }

            // Rename the temporary file to the destination file
            std::filesystem::rename(temp_file, destination_file);

            bufferManager.deletePage("../data/temp/"+sortedTable->tableName + "_Page" + to_string(i));

        }
    }
    }
        Cursor c1=Cursor(sortedTable->tableName,0);
        vector<Prop*> v3;
        vector<int> row2=c1.getNext();
        while(!row2.empty()){
            if(v3.empty() || v3[0]->id!=row2[colindg]){
                if(!v3.empty()){
                long long int z5=0,z6=0;
                switch (parsedQuery.groupAggregateType1)
                {
                case SUM:
                    z5=v3[0]->sum;
                    break;
                case COUNT:
                    z5=v3[0]->count;
                    break;
                case AVG:
                    z5=v3[0]->avg;
                    break;
                case MIN:
                    z5=v3[0]->min;
                    break;
                case MAX:
                    z5=v3[0]->max;
                    break;
                default:
                    break;
                }
                switch (parsedQuery.groupAggregateType2)
                {
                case SUM:
                    z6=v3[0]->sum1;
                    break;
                case COUNT:
                    z6=v3[0]->count1;
                    break;
                case AVG:
                    z6=v3[0]->avg1;
                    break;
                case MIN:
                    z6=v3[0]->min1;
                    break;
                case MAX:
                    z6=v3[0]->max1;
                    break;
                default:
                    break;
                }
                if(evaluateBinOp(z5,o1,parsedQuery.groupBinaryOperator)){
                    vector<long long int> k3={v3[0]->id,z6};
                    groupTable->writeRow(k3);
                }
                v3.pop_back();
            }
                
                Prop* z3=new Prop(row2[colindg],row2[colindg2],row2[colindg3]);
                v3.push_back(z3);
            }
            else{
                v3[0]->sum+=row2[colindg2];
                v3[0]->count+=1;
                v3[0]->min=min(v3[0]->min,(long long int)row2[colindg2]);
                v3[0]->max=max(v3[0]->max,(long long int)row2[colindg2]);
                v3[0]->avg=(v3[0]->sum)/(v3[0]->count);
                //
                v3[0]->sum1+=row2[colindg3];
                v3[0]->count1+=1;
                v3[0]->min1=min(v3[0]->min1,(long long int)row2[colindg3]);
                v3[0]->max1=max(v3[0]->max1,(long long int)row2[colindg3]);
                v3[0]->avg1=(v3[0]->sum1)/(v3[0]->count1);
            }
            row2=c1.getNext();
        }
    groupTable->blockify();
    tableCatalogue.insertTable(groupTable);
    tableCatalogue.deleteTable(sortedTable->tableName);
    return;
}