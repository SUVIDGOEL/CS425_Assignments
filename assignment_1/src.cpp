#include<bits/stdc++.h>
using namespace std;

string gen_fcs(string d, string p){
    int k = d.size();
    int n = (int)p.size() + k - 1;
    string code;
    string rem;
    for(int i=0;i<n-k;i++)d+="0";
    for(int i=0;i<=n-k;i++)rem += d[i];
    //cout << rem << '\n';
    int j=n-k+1;
    while(true){
        string temp(n-k+1, 0);
        int cnt = 0;
        while(cnt < n-k+1){
            temp[cnt] = (rem[cnt] == p[cnt])? '0' : '1';
            cnt++;
        }
        int pos = 0;
        while((temp[pos]!='1') && (pos < n-k+1))pos++;
        int need = pos;
        int i=pos;
        for(; i<n-k+1; i++){
            rem[i-pos] = temp[i];
        }
        //cout << j << '\n';
        //cout << "need: " << need << '\n';
        while((j<n) && (need>0)){
           rem[i-pos] = d[j];
           j++;
           need--;
           i++;
           //cout << j << '\n';
        }
        if(need){
            while(need--)rem.pop_back();
            if(!rem.empty()) reverse(rem.begin(), rem.end());
            while((int)rem.size() != n-k)rem+="0";
            reverse(rem.begin(), rem.end());
            return rem;
        }
        //cout << rem << '\n';
        //cout << j << '\n';
    }
}

string gen_codeword(string d, string p){
    string fcs = gen_fcs(d, p);
    cout << "FCS sequence generated: " << fcs << '\n';
    string code = d + fcs;
    cout << "Transmitted Frame(codeword): " << code << '\n';
    return code;
}

bool crc_check(string t, string p){
    int n = t.size();
    int k = n - (int)p.size() + 1;
    string d(k, '0');
    string rem(n-k, '0');
    int cnt = 0;
    while(cnt < k){
        d[cnt]=t[cnt];
        cnt++;
    }
    while(cnt < n){
        rem[cnt-k]=t[cnt];
        cnt++;
    }
    string fcs = gen_fcs(d, p);
    if(fcs == rem) return true;
    return false;
}

int main(){
    random_device rd;
    mt19937 gen(rd());
    bernoulli_distribution d(0.5);

    string mesg;
    for(int i=0;i<10;i++){
        int rand_val = d(gen);
        if(rand_val)mesg+="1";
        else mesg+="0";
    }
    cout << "Data bits: " << mesg << '\n';
    string P = "110101";
    string codeword = gen_codeword(mesg, P);
    string err_pos(15, '0');
    for(int i=0;i<15;i++){
        int rand_val = d(gen);
        if(rand_val)err_pos[i]='1';
    }
    cout << "Error position sequence: " << err_pos << '\n';
    string err_code = codeword;
    for(int i=0;i<15;i++){
        if(err_pos[i]=='1'){
            err_code[i] = (codeword[i]=='1')?'0':'1';
        }
    }
    cout << "Received Frame(with error): " << err_code << '\n';
    if(crc_check(err_code, P)){
        cout << "Accept: Received frame is error-free\n";
    }
    else cout << "Reject: Received frame has error\n";
}
