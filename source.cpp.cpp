#include<iostream>
#include"termcolor.hpp"
#include<cstring>
#include<cctype>
#include<fstream>
#include<ctime>
using namespace std;
using namespace termcolor;
const int MAX_VARS=5;
const int MAX_TOKENS=100;
const int MAX_PREMISES=5;
const int MAX_EXPR_LENGTH=200;
char tokens[MAX_TOKENS][4] ;
char postfix[MAX_TOKENS][4] ;
char variables[MAX_VARS];
int token_count=0;
int postfix_count=0;
int var_count =0; 
char last_expr1[MAX_EXPR_LENGTH]="";
char last_expr2[MAX_EXPR_LENGTH]="";
char last_premises[MAX_PREMISES][MAX_EXPR_LENGTH];
char last_conclusion[MAX_EXPR_LENGTH]="";
int last_premise_count=0;
bool last_equiv_result=false;
bool last_valid_result= false;
int last_operation= 0;
int get_precedence(char op) {
    switch(op)
    {
        case '!': 

        return 5;
        case '&':
        
        return 4;
        case '|':

        return 3;

        case '>': 
        return 2;

        case '=': 
        return 1;

        default: 
        return 0;
    }
}
bool op_not(bool a) 
{ 

    return !a; 
}
bool op_and(bool a,bool b)
{
    
    return a&&b; 
    }
bool op_or(bool a,bool b)
{ 
      
   return a || b; 
}
bool op_implies(bool a,bool b)
{ 
    
     return !a || b; 
}
bool op_equiv(bool a,bool b)
{ 
    
     return a==b; 
}
  
int tokenize(const char* input)
{
    token_count=0;
    char cleaned[MAX_EXPR_LENGTH];
    int len=0;
    for (int i=0;input[i] !='\0';i++) 
    {
        if(!isspace(input[i])) 
    {
        cleaned[len++]=toupper(input[i]);
     }
    }
    cleaned[len]='\0';
    if(len==0) 
    {
        cout<<"Error Empty input\n";
        return 0;
    }
    for(int i=0;i<len;i++) 
    {
        char c=cleaned[i];
        if(isalpha(c) && isupper(c))
        {
            tokens[token_count][0]=c;
            tokens[token_count][1]='\0';
            token_count++;
        }
        else if(c== '!' || c=='&' || c =='|' || c=='>' || c =='=') 
    {
            tokens[token_count][0]=c;
            tokens[token_count][1] ='\0';
            token_count++;
        }
        else if(c=='(' || c==')') 
    {
            tokens[token_count][0]=c;
            tokens[token_count][1]='\0';
            token_count++;
        }
        else 
        {
            cout<<"error unknown variable'"<<c<<"!'"<<endl;
            token_count=0;
            return 0;
        }
    }
    int bracket=0;
    for(int i=0;i<token_count;i++) 
    {
        if(tokens[i][0]=='(') 

        bracket++;

        if(tokens[i][0]==')')

        bracket--;
        if(bracket<0)
        {
            cout<<"error unmatched closing parenthesis\n";
            token_count=0;
            return 0;
        }
    }
    if (bracket !=0) 
    {
        cout<<"error unmatched opening parenthesis\n";
        token_count=0;
        return 0;
    }
    for(int i=1;i<token_count;i++) 
    {
        char a=tokens[i-1][0];
        char b=tokens[i][0];
        bool isOpA=(get_precedence(a) != 0 && a != '!');
        bool isOpB=(get_precedence(b) != 0 && b != '!');
        if (isOpA && isOpB) 
        {
            cout<<red<<"error consecutive operators '"<<a<<"' and '"<<b<<"'!"<<reset<<endl;
            token_count=0;
            return 0;
        }
    }
    return token_count;
}
int infix_to_postfix()
{
    postfix_count=0;
    char op_stack[MAX_TOKENS];
    int top=-1;
    for (int i=0;i<token_count;i++)
    {
        char c=tokens[i][0];
        if (isalpha(c) && isupper(c))
    {
            postfix[postfix_count][0]=c;
            postfix[postfix_count][1]='\0';
            postfix_count++;
        }
        else if (c=='(')
        {
            op_stack[++top]=c;
        }
        else if (c==')')
        {
            while (top>=0 && op_stack[top] !='(')
            {
                postfix[postfix_count][0]=op_stack[top--];
                postfix[postfix_count][1]='\0';
                postfix_count++;
            }
            if (top<0)
            {
                cout <<"error mismatched parentheses!"<< endl;
                return 0;
            }
            top--;
        }
        else if(get_precedence(c)) 
        {
            if (c=='!')
            {
                while (top>=0 && op_stack[top] != '(' && get_precedence(op_stack[top])>get_precedence(c))
                {
                    postfix[postfix_count][0]=op_stack[top--];
                    postfix[postfix_count][1]='\0';
                    postfix_count++;
                }
            } else
            {
                while(top>=0 && op_stack[top] != '(' &&get_precedence(op_stack[top]) >= get_precedence(c))
                {
                    postfix[postfix_count][0]=op_stack[top--];
                    postfix[postfix_count][1]='\0';
                    postfix_count++;
                }
            }
            op_stack[++top]=c;
        }
    }
    while(top>=0) 
    {
        if (op_stack[top]=='(')
        {
            cout <<"error Mismatched parentheses\n";
            return 0;
        }
        postfix[postfix_count][0]=op_stack[top--];
        postfix[postfix_count][1]='\0';
        postfix_count++;
    }
    return postfix_count;
}
bool evaluate_postfix(bool values[])
{
    bool st[MAX_TOKENS];
    int top=-1;
    for (int i=0;i<postfix_count;i++) 
    {
        char c=postfix[i][0];
        if (isalpha(c) && isupper(c))
        {
            bool found=false;
            for (int j=0;j<var_count;j++)
            {
                if (variables[j]==c)
                 {
                    st[++top]=values[j];
                    found=true;
                    break;
                }
            }
            if (!found) {
               cout<<red<<"Error unknown variable '"<<c<< "'!" <<endl<<reset;
               token_count=0;
               return false;
            }
        }
        else if (c=='!')
        {
            if (top<0)
            {
                cout<<"error missing operand for !\n";
                return false;
            }
            bool a=st[top--];
            st[++top]=op_not(a);
        }
        else {
            if(top < 1)
            {
                cout<<"error missing operands\n";
                return false;
            }
            bool b=st[top--];
            bool a=st[top--];
            bool r;
            switch(c) {
                case '&': 
                r=op_and(a, b); 
                break;
                case '|': 
                r=op_or(a, b); 
                break;
                case '>': 
                r=op_implies(a, b); 
                break;
                case '=': 
                r=op_equiv(a, b); 
                break;
                default:
                    cout << "error Unknown operator '" << c<<endl;
                    return false;
            }
            st[++top]=r;
        }
    }
    if(top !=0)
    {
        cout<<"error Invalid expression result\n";
        return false;
    }
    return st[top];
}
void extract_variables()
{
    var_count=0;
    for (int i=0;i<token_count;i++)
    {
        char c=tokens[i][0];
        if (isalpha(c) && isupper(c))
        {
            bool exists=false;
            for(int j=0;j<var_count;j++)
            {
                if(variables[j]==c)
                {
                    exists=true;
                    break;
                }
            }
            if(!exists && var_count < MAX_VARS)
            {
                variables[var_count++] =c;
            }
        }
    }
}

void generate_truth_table(const char* expr_name="")
{
    if (var_count > MAX_VARS) {
        cout<<"error Too many variables\n";
        return;
    }
    int rows=1<<var_count; 
    cout<<"\nTruth Table";
    if(strlen(expr_name)>0)
        cout<<"for:"<<expr_name<<"\n";
    cout<<yellow<<"-----------------------------------------------\n"<<reset;
    for (int i=0;i<var_count;i++)
    {
        cout<<" "<<variables[i]<<" ";
    }
    cout<<"| Result\n";
    cout<<yellow<<"-----------------------------------------------\n"<<reset;
    for(int r=0;r<rows;r++)
    {
        bool values[MAX_VARS];
        for(int i=0;i<var_count;i++)
        {
            values[i]=(r>>(var_count-1-i))&1;
            cout<<red<<" "<<(values[i] ?"T":"F")<<" "<<reset;
        }
        bool result=evaluate_postfix(values);
        cout<<green<<"| "<<(result ?"T":"F")<<"\n"<<reset;
    }
    cout<<yellow<<"-----------------------------------------------\n"<<reset;
}

void validate_argument(char premises[][MAX_EXPR_LENGTH],int pcount,char conclusion[])
{
    if (var_count>MAX_VARS)
    {
        cout<<blue<<"Error Too many variables\n"<<reset;
        return;
    }
    int rows=1<<var_count;
    bool valid=true;
    int counterexample_count=0;
    bool counterexamples[32][MAX_VARS];    
    cout<<blue<<"\nValidating Argument\n"<<reset;
    cout<<blue<<"Premises:\n"<<reset;
    for(int i=0;i<pcount;i++) 
        cout<<"  "<<premises[i]<<"\n";
    cout<<blue<<"Conclusion:"<<conclusion<<endl<<reset;
    cout<<yellow<<"------------------------------------------\n"<<reset;
    char premise_postfix[MAX_PREMISES][MAX_TOKENS][4];
    int premise_postfix_count[MAX_PREMISES];
    char concl_postfix[MAX_TOKENS][4];
    int concl_postfix_count;
    for (int i=0;i<pcount;i++)
    {
        tokenize(premises[i]);
        infix_to_postfix();
        premise_postfix_count[i] = postfix_count;
        for(int j = 0; j < postfix_count; j++)
            strcpy(premise_postfix[i][j], postfix[j]);
    }
    tokenize(conclusion);
    infix_to_postfix();
    concl_postfix_count=postfix_count;
    for(int j=0;j<postfix_count;j++)
        strcpy(concl_postfix[j],postfix[j]);
    for(int r=0;r<rows;r++)
    {
        bool values[MAX_VARS];
        for(int i=0; i<var_count;i++)
            values[i]=(r>>(var_count-1-i))&1;
        bool all_premises_true=true;
        for(int i=0; i<pcount;i++)
        {
            for(int j=0; j<premise_postfix_count[i];j++)
                strcpy(postfix[j],premise_postfix[i][j]);
            postfix_count=premise_postfix_count[i];
            if (!evaluate_postfix(values))
            {
                all_premises_true=false;
                break;
            }
        }
        for(int j=0;j<concl_postfix_count;j++)
            strcpy(postfix[j],concl_postfix[j]);
        postfix_count=concl_postfix_count;
        bool conclusion_true=evaluate_postfix(values);
        if (all_premises_true && !conclusion_true)
        {
            valid=false;
            for(int i = 0;i<var_count;i++)
                counterexamples[counterexample_count][i]=values[i];
            counterexample_count++;
        }
    }
    
    // Store for saving
    last_valid_result=valid;
    last_premise_count=pcount;
    for(int i=0;i<pcount;i++)
        strcpy(last_premises[i], premises[i]);
    strcpy(last_conclusion, conclusion);
    last_operation =2;
    if (valid)
    {
        cout<<blue<<"The argument is vALID.\n"<<reset;
    } else 
    {
        cout<<red<<" The argument is iNVALID.\n"<<reset;
        cout<<red<<"Counterexamples:"<<endl<<reset;
        for (int i=0;i<counterexample_count;i++)
        {
            cout<<"  ";
            for(int j=0; j<var_count;j++)
                cout<<green<<variables[j]<<"="<< (counterexamples[i][j]?"T":"F")<<" "<<reset;
            cout <<endl;
        }
    }
}

bool check_equivalence(const char* expr1, const char* expr2) 
{
    char tokens_backup1[MAX_TOKENS][4];
    char tokens_backup2[MAX_TOKENS][4];
    int token_count1, token_count2;
    if (!tokenize(expr1)) return false;
    token_count1 = token_count;
    for (int i=0;i<token_count1;i++)
        strcpy(tokens_backup1[i], tokens[i]);
    int postfix_count1 = infix_to_postfix();
    char postfix1[MAX_TOKENS][4];
    for (int i =0; i <postfix_count1;i++)
        strcpy(postfix1[i], postfix[i]);
    if (!tokenize(expr2)) return false;
    token_count2 = token_count;
    for (int i =0; i<token_count2;i++)
        strcpy(tokens_backup2[i], tokens[i]);
    int postfix_count2 = infix_to_postfix();
    char postfix2[MAX_TOKENS][4];
    for (int i= 0; i <postfix_count2;i++)
        strcpy(postfix2[i], postfix[i]);
    char all_vars[MAX_VARS];
    int all_var_count=0;
    auto add_var =[&](char v)
    {
        for (int i = 0; i < all_var_count; i++)
            if(all_vars[i] == v) 
            return;
        if(all_var_count < MAX_VARS) all_vars[all_var_count++] = v;
    };
    for(int i = 0; i < token_count1; i++)
        if (isalpha(tokens_backup1[i][0]) && isupper(tokens_backup1[i][0]))
            add_var(tokens_backup1[i][0]);
    for (int i = 0; i < token_count2; i++)
        if (isalpha(tokens_backup2[i][0]) && isupper(tokens_backup2[i][0]))
            add_var(tokens_backup2[i][0]);
    int rows = 1 << all_var_count;
    bool equivalent=true;
    bool differing_rows[32][MAX_VARS];
    int diff_count= 0;
    cout <<blue<<"\nChecking Equivalence..\n"<< reset;
    cout<< blue <<"Expression 1: "<< expr1 << endl << reset;
    cout <<blue << "Expression 2:" << expr2<< endl << reset;
    cout << yellow<< "----------------------------------------\n" <<reset;
    for (int r = 0; r < rows; r++) 
    {
        bool values[MAX_VARS];
        for(int i = 0; i < all_var_count; i++)
            values[i] =(r >> (all_var_count - 1 - i)) & 1;
        for (int i =0; i< all_var_count;i++)
            variables[i]= all_vars[i];
        var_count =all_var_count;
        for (int i =0; i <postfix_count1;i++)
            strcpy(postfix[i],postfix1[i]);
        postfix_count=postfix_count1;
        bool result1=evaluate_postfix(values);
        for (int i =0; i <postfix_count2;i++)
            strcpy(postfix[i],postfix2[i]);
        postfix_count= postfix_count2;
        bool result2= evaluate_postfix(values);
        if (result1 !=result2) {
            equivalent= false;
            for (int i= 0; i <all_var_count;i++)
                differing_rows[diff_count][i]= values[i];
            diff_count++;
        }
    }

    // Store for saving
    strcpy(last_expr1,expr1);
    strcpy(last_expr2,expr2);
    last_equiv_result= equivalent;
    last_operation =3;
    if (equivalent) 
    {
        cout<<cyan<<"The expressions are LOGICALLY EQUIVALENT.\n" <<reset;
    } else 
    {
        cout <<red << "The expressions are not equivalent.\n"<< reset;
        cout << green<< "Differing truth assignments:\n" <<reset;
        for (int i =0; i <diff_count;i++)
        {
            cout<< "  ";
            for (int j =0; j <all_var_count;j++)
                cout << green<< all_vars[j] << "=" <<(differing_rows[i][j] ? "T" : "F")<< " " << reset;
            cout<< endl;
        }
    }
    return equivalent;
}
//Save Truth Table 
void save_truth_table(const char* filename, const char* expr_name, bool csv_format = false) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout<< "Error: Could not open file " << filename<<" for writing!\n";
        return;
    }
    time_t now=time(0);
    char* timestamp=ctime(&now);
    if (csv_format)
    {
        file<<"Timestamp:"<<timestamp;
        file<<" Expression: "<<expr_name<<endl;
        for (int i=0;i<var_count;i++) {
            file<<variables[i]<<",";
        }
        file<<"Result"<<endl;
        int num_rows = 1 << var_count;
        for (int row = 0; row < num_rows; row++) {
            bool values[MAX_VARS];
            for (int i = 0; i < var_count; i++) {
                values[i] = (row >> (var_count - 1 - i)) & 1;
                file << (values[i] ? "1" : "0");
                if (i < var_count) file << ",";
            }
            bool result = evaluate_postfix(values);
            file << (result ? "1" : "0") << endl;
        }
    } else {
        file << "ALRS Output" << endl;
        file << "Timestamp: " << timestamp;
        file << "Variables: ";
        for (int i = 0; i < var_count; i++) {
            file << variables[i] << " ";
        }
        file << endl;
        file << "Expression: "<< expr_name << endl;
        file<< "-----------------------------------------\n";
        for (int i = 0; i < var_count; i++) {
            file<<variables[i] << " ";
        }
        file<<"| Result\n";
        file<< "-----------------------------------------\n";
        int num_rows = 1 << var_count;
        for (int row = 0; row < num_rows; row++) {
            bool values[MAX_VARS];
            for (int i = 0; i < var_count; i++) {
                values[i] = (row >> (var_count - 1 - i)) & 1;
                file << (values[i] ? "T" : "F") << " ";
            }
            bool result = evaluate_postfix(values);
            file << "| " << (result ? "T" : "F") << endl;
        }
        file<<"-----------------------------------------" << endl;
    }
    file.close();
    cout<<"Truth Table Saved To "<<filename<<endl;
}

//Save equivalence Result
void save_equivalence(const char* filename) {
    if (last_operation !=3 || strlen(last_expr1) ==0)
    {
        cout<< red << "No equivalence check Performed yet!\n"<< reset;
        return;
    }  
    ofstream file(filename);
    if (!file.is_open()) 
    {
        cout << "error could not open file " << filename <<" for writing!\n";
        return;
    }
    time_t now = time(0);
    char* timestamp = ctime(&now);
    file<< "=========================================\n";
    file << "   ALRS -- Equivalence Check Result\n";
    file << "=========================================\n";
    file<< "Timestamp: "<<timestamp;
    file << "-----------------------------------------\n";
    file<< "Expression 1:" <<last_expr1 << endl;
    file << "Expression 2: "<< last_expr2 <<endl;
    file << "-----------------------------------------\n";
    file<< "Result: ";
    if (last_equiv_result)
    {
        file<<"LOGICALLY EQUIVALENT\n";
    } else {
        file<<"NOT EQUIVALENT\n";
    }
    file << "=========================================\n";
    
    file.close();
    cout<<green<<"Equivalence result saved to "<< filename << endl << reset;
}

// NEW FUNCTION: Save Argument Validation Result  
void save_validation(const char* filename) {
    if(last_operation != 2 || last_premise_count ==0)
    {
        cout << red<< "No argument validation performed yet!\n"<< reset;
        return;
    }
    ofstream file(filename);
    if (!file.is_open())
    {
        cout <<"error Could not open file " << filename <<" for writing!\n";
        return;
    }
    time_t now=time(0);
    char* timestamp=ctime(&now);
    file << "=========================================\n";
    file<< "   ALRS -- Argument Validation Result\n";
    file <<"=========================================\n";
    file<< "Timestamp: "<<timestamp;
    file << "-----------------------------------------\n";
    file <<"PREMISES:\n";
    for(int i=0;i<last_premise_count;i++) 
    {
        file<<"  P" <<(i+1) << ": " <<last_premises[i] <<endl;
    }
    file<< "-----------------------------------------\n";
    file << "CONCLUSION:" <<last_conclusion << endl;
    file<< "-----------------------------------------\n";
    file<<"Result:";
    if(last_valid_result)
    {
        file<< "VALID ARGUMENT\n";
        file <<"(Conclusion follows logically from premises)\n";
    } else
    {
        file<<"Invalid Argument\n";
        file<<"counterexample exists where Premises are True but conclusion is False)\n";
    }
    file<<"=========================================\n";
    file.close();
    cout<<green<<"validation result saved to "<< filename<<endl<<reset;
}
void print_menu() 
{
    cout<<red<<"\n=== Automated Logical Reasoning System ===\n"<<reset;
    cout<<magenta<<"1.Generate truth Table for expression\n"<<reset;
    cout<<magenta<<"2. Validate an argument (Premises ----> conclusion)\n"<<reset;
    cout<<magenta<<"3. Check equivalence of two Expressions\n"<<reset;
    cout<<magenta<<"4.Save current truth table to File\n"<<reset;
    cout<<magenta<<"5 Save equivalence result to file\n"<<reset;
    cout<<magenta<<"6. Save validation result to file\n"<<reset;
    cout<<magenta<<"7.Exit\n"<<reset;
    cout<<green<<"Enter your choice (1-7): \n"<<reset;
}
int main()
{
    char input[MAX_EXPR_LENGTH];
    int choice;
    cout<<blue<<"Welcome To The Automated Logical Reasoning System!\n"<<reset;
    while (true) {
        print_menu();
        cin>>choice;
        cin.ignore();
        switch(choice) {
            case 1: {
                cout <<green<<"Enter Logical Expression: "<<reset;
                cin.getline(input, MAX_EXPR_LENGTH);
                if (tokenize(input) && infix_to_postfix()) {
                    extract_variables();
                    generate_truth_table(input);
                    last_operation = 1;
                }
                break;
            }
            case 2: {
                int premise_count;
                cout<<green<<"Enter number of premises (1-" << MAX_PREMISES << "): "<<reset;
                cin >> premise_count;
                cin.ignore();
                if (premise_count < 1 || premise_count > MAX_PREMISES) {
                    cout <<red<<"invalid number of premises!\n"<<reset;
                    break;
                }
                char premises[MAX_PREMISES][MAX_EXPR_LENGTH];
                char conclusion[MAX_EXPR_LENGTH];
                for (int i = 0; i < premise_count; i++) {
                    cout <<green<<"Enter Premise "<<(i+1)<<": "<<reset;
                    cin.getline(premises[i], MAX_EXPR_LENGTH);
                }
                cout<<green << "Enter Conclusion:"<<reset;
                cin.getline(conclusion, MAX_EXPR_LENGTH);
                if (tokenize(premises[0]) && infix_to_postfix()) {
                    extract_variables();
                    validate_argument(premises, premise_count, conclusion);
                }
                break;
            }
            case 3: {
                char expr1[MAX_EXPR_LENGTH], expr2[MAX_EXPR_LENGTH];
                cout <<cyan<<"Enter first expression:"<<reset;
                cin.getline(expr1, MAX_EXPR_LENGTH);
                cout<<cyan<<"Enter second expression:"<<reset;
                cin.getline(expr2, MAX_EXPR_LENGTH);
                check_equivalence(expr1, expr2);
                break;
            }
            case 4: {
                if (token_count ==0 || last_operation!= 1) {
                    cout<<red<<"no truth table generated! Please generate one first (Option 1).\n"<<reset;
                    break;
                }
                char filename[100];
                int format_choice;
                cout<<green<< "Enter filename: "<<reset;
                cin.getline(filename, 100);
                cout<<green<<"Choose Format (1 for TXT,2 for CSV):"<<reset;
                cin>>format_choice;
                cin.ignore();
                save_truth_table(filename, input, format_choice == 2);
                break;
            }
            case 5: {
                char filename[100];
                cout<<green<<"Enter Filename for equivalence Result: "<<reset;
                cin.getline(filename, 100);
                save_equivalence(filename);
                break;
            }
            case 6: {
                char filename[100];
                cout<<green<<"Enter Filename for validation Result: "<<reset;
                cin.getline(filename, 100);
                save_validation(filename);
                break;
            }
            case 7:
                cout<<yellow<<"Thank you for Using the automated logical Reasoning System!\n"<< reset;
                return 0;
            default:
                cout<<red<<"invalid choice please try again.\n"<<reset;
        }
    }
}