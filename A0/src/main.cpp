#include <iostream>
#include <string>
using namespace std;

void Encrypt(string &message , int rshift)  //function for Encrypting the message
{
    for(int i = 0 ; i < message.length() ; i++)
        {
            if(message[i] == 32)
            continue;
            if(message[i] > 64 && message[i] < 91)
            {
                message[i] += rshift;
                while(message[i] > 90)
                {
                message[i] -= 26;
                }
            }
            if(message[i] > 96 && message[i] < 123)
            {
                message[i] += rshift;
                while(message[i] > 122)
                {
                message[i] -= 26;
                }
            }
        }
}

void Decrypt(string &message , int rshift)  //function for Decrypting the message
{
    for(int i = 0 ; i < message.length() ; i++)
        {
            if(message[i] == 32)
            continue;
            if(message[i] > 64 && message[i] < 91)
            {
                message[i] -= rshift;
                while(message[i] < 65)
                {
                message[i] += 26;
                }
            }
            if(message[i] > 96 && message[i] < 123)
            {
                message[i] -= rshift;
                while(message[i] < 97)
                {
                message[i] += 26;
                }
            }
        }
}

int main()
{
    string message;
    int rshift;
    string what_to_do;
    getline(cin , message);
    cin >> rshift >> what_to_do;
    if(what_to_do == "Encrypt")
    {
        Encrypt(message , rshift);
    }
    if(what_to_do == "Decrypt")
    {
        Decrypt(message , rshift);
    }
    cout << message << endl;
    return 0;
}
