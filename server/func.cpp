#include "header.h"

#include "structs.h"

using namespace std;

void system1(string command){
    system(command.c_str());
}

string ReadJson(){
    ifstream file("schema.json");
    string out;
    getline(file, out, '\0');
    file.close();
    return out;
}

string GetNextWord(string settings_string, size_t& i){
    while (settings_string[i] != '\"' && settings_string[i] != '\'')
    {
        if(i == settings_string.size()){
            return "-1";
        }
        else if(settings_string[i] == '}'){
            i++;
            return "}";
        }
        else if(settings_string[i] == '{'){
            i++;
            return "{";
        }else if(settings_string[i] == ']'){
            i++;
            return "]";
        }
        else if(settings_string[i] == '['){
            i++;
            return "[";
        }
        else if(settings_string[i] == ','){
            i++;
            return ",";
        }
        i++;
    }
    i++;
    string word = "";
    while (settings_string[i] != '\"' && settings_string[i] != '\'')
    {
        word+=settings_string[i];
        i++;
    }
    i++;
    return word;
}

int GetNextNumber(string settings_string, size_t& i){
    while (settings_string[i] < '0' || settings_string[i] > '9'){
        i++;
    }
    int out = 0;
    while (settings_string[i] >= '0' && settings_string[i] <= '9'){
        out *= 10;
        out += settings_string[i] - '0';
        i++;
    }
    return out;
    
}

tabls* GetTabls(string settings_string, size_t& runner){
    tabls* tabl_list = new tabls;
    tabls* this_tabl = tabl_list;
    string word = GetNextWord(settings_string, runner);
    if(word != "{"){
        return tabl_list;
    }
    while (true)
    {
        
        word = GetNextWord(settings_string, runner);
        if(word == "}"){
            break;
        }
        if(this_tabl->name != ""){
            this_tabl->next = new tabls;
            this_tabl = this_tabl->next;
        }
        this_tabl->name = word;
        if(GetNextWord(settings_string, runner) == "["){
            this_tabl->colon_names = this_tabl->name + "_pk,";
            while (true)
            {
                word = GetNextWord(settings_string, runner);
                if(word == "]"){
                    break;
                }
                this_tabl->colon_names += word;
            }
            word = GetNextWord(settings_string, runner);
            
        }
        
    }
    
    return tabl_list;

}

setting GetSettings(string settings_string){
    setting settings;
    size_t runner = 0;
    string word;
    while (word != "-1"){
        word = GetNextWord(settings_string, runner);
        if(word == "name"){
            settings.name = GetNextWord(settings_string, runner);
        }
        else if(word == "tuples_limit"){
            settings.tuples_limit = GetNextNumber(settings_string, runner);
        }
        else if(word == "structure"){
            settings.tabl_list = GetTabls(settings_string, runner);
        }
    }
    return settings;
}

void ImplementSettings(setting settings){
    system1("rm -r \"" + settings.name + "\"");
    system1("mkdir \"" + settings.name + "\"");
    tabls* tabl_list = settings.tabl_list;
    while (tabl_list != nullptr)
    {
        system1("cd \"" + settings.name + "\" && mkdir \"" + tabl_list->name + "\"");
        ofstream file(settings.name + "/" + tabl_list->name + "/1.csv", ios_base::out);
        file << tabl_list->colon_names;
        file.close();
        file.open(settings.name + "/" + tabl_list->name + "/" + tabl_list->name + "_pk_sequence.txt", ios_base::out);
        file << 0;
        file.close();
        tabl_list = tabl_list->next;
    }
}

bool isFullCsv(string folder, string tabl, int num, int tuples_limit){
    string num_string = to_string(num);
    ifstream file(folder + "/" + tabl + "/" + num_string + ".csv");
    string temp = "";
    while (getline(file,temp)){
        tuples_limit--;
    }
    file.close();
    if(tuples_limit <= 0){
        return 1;
    }
    return 0;
}

bool isEmptyCsv(string folder, string tabl, string num_string){
    ifstream file(folder + "/" + tabl + "/" + num_string + ".csv");
    string temp = "";
    if (getline(file,temp)){
        file.close();
        return 0;
    }
    file.close();
    return 1;
}

void PushLine(string new_line, string folder, string tabl, int tuples_limit){
    int csv_num = 1;
    while(isFullCsv(folder, tabl, csv_num, tuples_limit)){
        csv_num++;
    }
    string csv_num_string = to_string(csv_num);
    if(!isEmptyCsv(folder, tabl, csv_num_string)){
        new_line = '\n' + new_line;
    }
    ofstream file(folder + "/" + tabl + "/" + csv_num_string + ".csv", ios_base::app);

    file << new_line;
    file.close();
}

void Insert(string command, string folder, int tuples_limit){
    istringstream command_stream(command);
    string word = "";
    command_stream >> word;
    command_stream >> word;
    string tabl = "";
    command_stream >> tabl;
    ifstream file_in(folder + "/" + tabl + "/" + tabl + "_pk_sequence.txt");
    int inkr = 0;
    file_in >> inkr;
    file_in.close();
    inkr++;
    ofstream file_out(folder + "/" + tabl + "/" + tabl + "_pk_sequence.txt", ios_base::out);
    file_out << inkr;


    string new_line = to_string(inkr) + ',';
    size_t runner = 0;
    while(command[runner] != '('){
        runner++;
    }
    word = "";
    while(word != "-1"){
        new_line += word;
        word = GetNextWord(command, runner);
    }
    PushLine(new_line, folder, tabl, tuples_limit);

}

string SeparateColon(string& tabl_colon){
    string tabl;
    string colon;
    size_t i = 0;
    for(; tabl_colon[i] != '.'; i++){
        tabl += tabl_colon[i];
    }
    i++;
    for(; i < tabl_colon.size(); i++){
        colon += tabl_colon[i];
    }
    tabl_colon = tabl;
    if(colon[colon.size()-1] == ','){
        colon.pop_back();
    }
    return colon;

}

string GetAllLines(string folder, string tabl){
    string out = "";
    int csv_num = 1;
    string csv_num_string = to_string(csv_num);
    while(!isEmptyCsv(folder,tabl,csv_num_string)){
        ifstream file(folder + "/" + tabl + "/" + csv_num_string + ".csv");
        string temp = "";
        getline(file,temp,'\0');
        if(csv_num > 1){
            temp = '\n' + temp;
        }
        out += temp;
        csv_num++;
        csv_num_string = to_string(csv_num);
    }
    return out;
}

void CrossJoin(string& text1, string text2){
    string out = "";
    istringstream text1_stream(text1);
    istringstream text2_stream(text2);
    string temp1, temp2;
    getline(text1_stream, temp1);
    getline(text2_stream, temp2);
    out = temp1 + ',' + temp2 + '\n';
    while(getline(text1_stream, temp1)){
        istringstream text2_stream_cycle(text2);
        getline(text2_stream_cycle, temp2);
        while (getline(text2_stream_cycle, temp2))
        {
            out += temp1 + ',' + temp2 + '\n';
        }
        
    }
    out.pop_back();
    text1 = out;

}

void From(string all_tabls, string folder, lines& selected_lines){
    istringstream all_tabls_stream(all_tabls);
    tabl_list tabls;
    string tabl;
    while(all_tabls_stream >> tabl){
        if(tabl[tabl.size()-1] == ','){
            tabl.pop_back();
        }
        tabls.pushBack(tabl);
    }
    str_node* tabls_runner = tabls.head;
    string text = GetAllLines(folder, tabls_runner->value);
    tabls_runner = tabls_runner->next;
    while (tabls_runner != nullptr)
    {
        string new_text = GetAllLines(folder, tabls_runner->value);
        CrossJoin(text, new_text);
        tabls_runner = tabls_runner->next;
    }

    selected_lines.text = text;
    
}

void PopSides(string& str){
    string new_str = "";
    for(size_t i = 1; i < str.size() - 1; i++){
        new_str += str[i];
    }
    str = new_str;
}

int GetOneColon(string top, string tabl, string colon){
    int n = 0;

    istringstream top_stream(top);
    string temp = "";
    

    while(getline(top_stream,temp,',')){
        if(temp.size() < 4){
            continue;
        }
        string cut_temp = temp;
        cut_temp.pop_back();
        cut_temp.pop_back();
        cut_temp.pop_back();
        if(cut_temp == tabl){
            break;
        }
        n++;
    }
    while (true)
    {
        if(temp == colon){
            return n;
        }
        if(!(getline(top_stream,temp,','))){
            break;
        }
        n++;
    }
    

    return n;
}

string GetItem(string line, int num){
    istringstream line_stream(line);
    string temp = "";
    while(getline(line_stream, temp, ',')){
        if(num <= 0){
            break;
        }
        num--;
    }
    return temp;
}

bool isEqual(string top, string line, string tabl, string compare_to){
    string colon = SeparateColon(tabl);
    string compare_tabl = "";
    string compare_colon = "";
    int colon_num_1 = GetOneColon(top, tabl, colon);
    int colon_num_2 = -1;
    if(compare_to[0] == '\''){
        PopSides(compare_to);
    }
    else{
        compare_colon = SeparateColon(compare_to);
        compare_tabl = compare_to;
        colon_num_2 = GetOneColon(top, compare_tabl, compare_colon);
    }
    string item_1 = GetItem(line, colon_num_1);
    string item_2 = colon_num_2 == -1 ? compare_to : GetItem(line, colon_num_2);

    return item_1 == item_2;

}

void FilterLines(string& text, string tabl_colon, string compare_to){
    
    string top = "";
    istringstream text_stream(text);
    getline(text_stream,top);
    string new_text = top + '\n';
    string temp = "";
    while(getline(text_stream, temp)){
        if(isEqual(top, temp, tabl_colon, compare_to)){
            new_text += temp + '\n';
        }
    }
    new_text.pop_back();
    text = new_text;
}

bool IsInText(string text, string line){
    istringstream text_stream(text);
    string temp;
    while (getline(text_stream, temp))
    {
        if(temp == line){
            return 1;
        }
    }
    return 0;
}

void MergeText(string& text, string new_text){
    string new_text_no_repeats;
    istringstream new_text_stream(new_text);
    string temp = "";
    while (getline(new_text_stream, temp))
    {
        if(!IsInText(text,temp)){
            new_text_no_repeats += temp + '\n';
        }
    }
    new_text_no_repeats.pop_back();
    text += '\n' + new_text_no_repeats;
    
}

void Where(string command, lines& selected_lines){
    string full_text = selected_lines.text;
    istringstream command_stream(command);
    string word;
    while(word != "WHERE"){
        command_stream >> word;
    }
    string tabl_colon = "";
    string compare_to = "";
    string sign = "";
    command_stream >> tabl_colon;
    command_stream >> sign;
    command_stream >> compare_to;
    if(sign != "="){
        return;
    }
    FilterLines(selected_lines.text, tabl_colon, compare_to);
    command_stream >> word;
    while (word == "AND" || word == "OR")
    {
        if(word == "AND"){
            command_stream >> tabl_colon;
            command_stream >> sign;
            command_stream >> compare_to;
            FilterLines(selected_lines.text, tabl_colon, compare_to);
            if(!(command_stream >> word)) break;
        }
        if(word == "OR"){
            command_stream >> tabl_colon;
            command_stream >> sign;
            command_stream >> compare_to;
            string new_text = full_text;
            FilterLines(new_text, tabl_colon, compare_to);
            MergeText(selected_lines.text, new_text);
            if(!(command_stream >> word)) break;
        }

    }
    
}

void Select(string command, string folder, lines& selected_lines){
    istringstream command_stream(command);
    string word;
    command_stream >> word;
    command_stream >> word;
    while (word != "FROM")
    {
        string colon = SeparateColon(word);
        colons_node* new_node = new colons_node{word, colon, selected_lines.colons};
        selected_lines.colons = new_node;
        command_stream >> word;
    }
    command_stream >> word;
    string from = "";
    while(word != "WHERE"){
        from += word + ' ';
        if(!(command_stream >> word)) break;
    }
    From(from,folder,selected_lines);
    if(word == "WHERE"){
        Where(command, selected_lines);
    }    
}

int_list GetColonsNums(lines selected_lines){
    int_list out;
    string top = "";
    for(char i : selected_lines.text){
        if(i == '\n'){
            break;
        }
        top += i;
    }
    colons_node* runner = selected_lines.colons;
    while (runner != nullptr)
    {
        out.Push(GetOneColon(top, runner->tabl, runner->colon));
        runner = runner->next;
    }
    
    return out;
}

void OnlySelected(string& line, int_list all_colons){
    istringstream line_stream(line);
    string temp = "";
    string new_line = "";
    int n = 0;
    while(getline(line_stream, temp, ',')){
        if(all_colons.Consists(n)){
            new_line += temp + ',';
        }
        n++;
    }
    if(new_line != ""){
        new_line.pop_back();
    }
    line = new_line;
}

string PrintLines(lines selected_lines, ostream& out){
    int_list all_colons = GetColonsNums(selected_lines);
    string temp = "";
    istringstream text_stream(selected_lines.text);
    getline(text_stream, temp);
    string result = "";
    while (getline(text_stream, temp))
    {
        OnlySelected(temp, all_colons);
        out << temp << endl;
        result += temp + '\n';
    }
    return result;
    
}

void DeleteLines(string& text, string lines_text){
    istringstream text_stream(text);
    string new_text = "";
    getline(text_stream, new_text);
    string temp = "";
    while (getline(text_stream, temp))
    {
        if(!IsInText(lines_text,temp)){
            new_text += '\n' + temp;
        }
    }
    text = new_text;
    
}

void RewriteTabl(string folder, string tabl, string text, int tuples_limit){
    system1("rm \"" + folder + "\"/\"" + tabl + "\"" + "/*.csv");
    string temp = "";
    istringstream text_stream(text);
    while (getline(text_stream, temp)){
        PushLine(temp, folder, tabl, tuples_limit);
    }
}

void Delete(string command, string folder, int tuples_limit){
    string tabl = "";
    istringstream command_stream(command);
    command_stream >> tabl;
    command_stream >> tabl;
    command_stream >> tabl;
    string word = "";
    lines lines_to_delete;
    lines_to_delete.colons = new colons_node{tabl, tabl + "_pk", nullptr};
    From(tabl, folder, lines_to_delete);
    string full_text = lines_to_delete.text;
    command_stream >> word;
    if(word == "WHERE"){
        Where(command, lines_to_delete);
    } 
    DeleteLines(full_text, lines_to_delete.text);
    RewriteTabl(folder, tabl, full_text, tuples_limit);
}

string AllCommands(string command, setting settings){
    istringstream command_stream(command);
    string word;
    command_stream >> word;
    if(word == "INSERT"){
        Insert(command, settings.name, settings.tuples_limit);
        return "Запрос выполнен";
    }
    if(word == "SELECT"){
        lines selected_lines;
        string result = "";
        Select(command, settings.name, selected_lines);
        result = PrintLines(selected_lines, cout);
        return result;
    }
    if(word == "DELETE"){
        Delete(command, settings.name, settings.tuples_limit);
        return "Запрос выполнен";
    }
}

void InitFile() {
    ifstream testFile("lock.txt");
    if (!testFile.is_open()) {
        ofstream newFile("lock.txt");
        newFile << "0" << endl;
        newFile.close();
    } else {
        testFile.close();
    }
}

bool IsLocked() {
    ifstream file("lock.txt");
    if (!file.is_open()) {
        InitFile();
        return false;
    }
    
    string content;
    getline(file, content);
    file.close();
    
    return content == "1";
}


void EnterProgram() {
    ofstream file("lock.txt");
    if (file.is_open()) {
        file << "1" << endl;
        file.close();
    }
}

void ExitProgram() {
    ofstream file("lock.txt");
    if (file.is_open()) {
        file << "0" << endl;
        file.close();
    }
}


//Функции из сервера
bool ExitOrNO(const char* meaning){
    for(size_t i=0; i< strlen(meaning); ++i){
        if(meaning[i] == SYMBOL){
            return true;
        }
    }
    return false;
 }

void ErrorOrNo(int meaning){
    if(meaning<0){
        cout<<"Error\n";
        exit(0);
    }
 }

void ClientOrServer(char* buffer){
    if(ExitOrNO(buffer)){
        cout<<"Goodbye... \n";
    }
}

//Отправление сообщения
 void sendAMessage(int system, char* buffer, setting cond){
    //Проверка не символ ли
     if(ExitOrNO(buffer)){
        cout<<"Goodbye... \n";
        return;
    }
    //Новый код
    string str="";
    //перенесла в строку
    for(size_t i=0; i<strlen(buffer);i++){
        str += buffer[i];
    }
    for(size_t i = 0; i < 50; i++) {
        buffer[i] = '\0';
    }
    string result = AllCommands(str, cond);
    //Обратно
    for(size_t i = 0; i < result.length();i++){
        buffer[i]=result[i];
    } 
    //Отправляет сообщение  сервису
    send(system, buffer, MAX_SIZE_BUF,0);
    
 }

 //Принять сообщение
 void AcceptTheMessage(int system, char* buffer){
     recv(system, buffer, MAX_SIZE_BUF, 0);
    //Проверка не символ ли
   ClientOrServer(buffer);

 }

 //Связь с клиентом
 void Communication_With_Client(int server, setting cond){
    mutex g_lock;
    char buffer[MAX_SIZE_BUF];
        //Копирует сообщение в буфер.
        strcpy(buffer, "=> Server connected!\n");

        //Отправляет сообщение клиенту.
        send(server, buffer, MAX_SIZE_BUF, 0);
        cout<<"=> Connected to the client "<<endl<<"Enter "<<SYMBOL<<" to end the connection\n\n";
        //Если клиент не завершил
        while(true){
            AcceptTheMessage(server, buffer);
           if(ExitOrNO(buffer)){
                break;
            }
            g_lock.lock();
            cout<<"Client № "<<server-3<<" : "<<endl;
            cout<<buffer<<endl;
            cout<<"Server : ";
            sendAMessage(server, buffer, cond);
            cout<<"Запрос выполнен"<<endl;
            //sleep(5);
            g_lock.unlock();
             
        }
 }
