#include<bits/stdc++.h>
using namespace std;

int priority(char ch){
    if(ch=='^') return 3;
    else if(ch=='*' || ch=='/' || ch=='%') return 2;
    else if(ch=='+' || ch=='-') return 1;
    return -1;
}

string InToPost(string s){
    stack<char> stk;
    string output="";
    for(char ch:s){
        if(isalpha(ch)) output+=ch;
        else if(ch=='(') stk.push(ch);
        else if(ch==')'){
            while(!stk.empty() && stk.top()!='('){
                output+=stk.top();
                stk.pop();
            }
            stk.pop();
        }
        else{
            if(stk.empty()) stk.push(ch);
            else{
                while(!stk.empty() && stk.top()!='(' && (priority(ch)<priority(stk.top()) || (priority(ch)==priority(stk.top()) && ch!='^'))){
                    output+=stk.top();
                    stk.pop();
                }
                stk.push(ch);
            }
        }
    }
    while(!stk.empty()){
        output+=stk.top();
        stk.pop();
    }
    return output;
}

string PreToPost(string s){
reverse(s.begin(),s.end());
    stack<string> stk;
    for(char ch:s){
        if(isalpha(ch)){
            string str="";
            str+=ch;
            stk.push(str);
        }
        else{
            if(stk.size()>=2){
                string op1=stk.top();
                stk.pop();
                string op2=stk.top();
                stk.pop();
                stk.push(op1+op2+ch);
            }
        }
    }
    return stk.top();
}

int PostfixEval(string s,unordered_map<char,int>& val){
    stack<int> stk;
    for(char ch:s){
        if(isalpha(ch)){
            stk.push(val[ch]);
        }
        else{
            int a =stk.top();
            stk.pop();
            int b=stk.top();
            stk.pop();
            int ans;
            if(ch=='+') ans=a+b;
            else if(ch=='-') ans=b-a;
            else if(ch=='*') ans=a*b;
            else if(ch=='/') ans=b/a;
            else if(ch=='^') ans=(int)pow(b,a);
            else if(ch=='%') ans=b%a;
            stk.push(ans);
        }
    }
    return stk.top();
}

int main() {
    string s;
    cin>>s;

    string type;
    cin>>type;
    
    unordered_map<char,int> val;
    set<char> variables;
    for(char ch : s) {
        if(isalpha(ch))
            variables.insert(ch);
    }
    int n=variables.size();
    for(int i=0;i<n;i++){
        char ch;
        int a;
        cin>>ch >> a;
        val[ch]=a;
    }

    string str;
    if(type=="postfix") str=s;
    else if(type=="prefix") str=PreToPost(s);
    else if(type=="infix") str=InToPost(s);
    else{
        cout<< "invalid type";
        return 0;
    }
    cout<< PostfixEval(str,val);
    return 0;
}