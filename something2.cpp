// Program 1: Caesar Cipher Program - In C++
#include <iostream>
#include <string>
using namespace std;

int main() {
  string text;
  int shift;

  cout << "Enter message: ";
  getline(cin, text);

  cout << "Enter shift value between 0 and 25: ";
  cin >> shift;

  for (char &ch : text) {
    if (ch >= 'A' && ch <= 'Z') {
      ch = 'A' + (ch - 'A' + shift) % 26;
    }
    else if (ch >= 'a' && ch <= 'z') {
      ch = 'a' + (ch - 'a' + shift) % 26;
    }
  }

  cout << "Encrypted message: " << text << endl;

  return 0;
}


// Program 2: Rail Fence Cipher Program - In C++
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
  string text;
  int rails;
  cout << "Enter message: ";
  getline(cin, text);
  cout << "Enter number of rails: ";
  cin >> rails;
  if (rails <= 1) {
    cout << "Encrypted message: " << text << endl;
    return 0;
  }
  vector<string> fence(rails);
  int row = 0;
  int direction = 1;
  for (char ch : text) {
    fence[row] += ch;

    if (row == 0)
      direction = 1;
    else if (row == rails - 1)
      direction = -1;

    row += direction;
  }
  string encrypted;
  for (string rail : fence)
    encrypted += rail;

  cout << "Encrypted message: " << encrypted << endl;

  return 0;
}


// Program 3: Columnar Transposition Cipher Program - In C++
#include <bits/stdc++.h>
using namespace std;

int main() {
  string text, key;

  cout << "Enter message: ";
  getline(cin, text);

  cout << "Enter key: ";
  cin >> key;

  int cols = key.length();
  int rows = (text.length() + cols - 1) / cols;

  vector<vector<char>> matrix(rows, vector<char>(cols, 'X'));
  int k = 0;
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (k < text.length())
        matrix[i][j] = text[k++];
    }
  }
  string sortedKey = key;
  sort(sortedKey.begin(), sortedKey.end());
  string encrypted;
  for (char ch : sortedKey) {
    int col = key.find(ch);

    for (int i = 0; i < rows; i++)
      encrypted += matrix[i][col];

    key[col] = '#';
  }
  cout << "Encrypted message: " << encrypted << endl;
  return 0;
}


// Program 4: Finding First Address, Last Address and Total Number of Address for a given IPV4 address
#include<bits/stdc++.h>
using namespace std;

string ipAddress = "205.15.37.39";
unsigned int cidr = 28;
void shiftTheBits(uint32_t* num,uint8_t to_Or){
  *num = (*num)<<8;
  *num = (*num) | to_Or;
}
void convertBackToDecimal(uint32_t firstAdd, uint8_t outAdd[]){
  uint32_t temp =firstAdd;
  int k=3;
  for(int i=0;i<4;i++){
    int divisor = pow(256,k--);
    outAdd[i] = temp/divisor;
    temp = firstAdd%divisor;
  }

}
uint32_t convertIptoDecimal(){
  uint32_t ipAdd = 0;
  int l=0;
  for(int i=0;i<4;i++){
    int k=l;
    while(ipAddress[k] != '.' && ipAddress[k] != '\0'){
      k++;
    }
    uint8_t tempOctet = 0;
    while(l < k){
      uint8_t digit = ipAddress[l] - '0';
      tempOctet = tempOctet*10 + digit;
      l++;
    }
    shiftTheBits(&ipAdd,tempOctet);

    if(ipAddress[k] == '.') l=k+1;
    else l=k;
  }
  return ipAdd;
}
void findTheFirstAdd(){
  // cidr > 0
  int toflip = (32-cidr);
  uint32_t compMask = 1U << toflip ;
  compMask = ~(compMask -1);

  uint32_t orgAdd = convertIptoDecimal();

  uint32_t firstAddress = orgAdd&compMask;

  uint8_t outAdd[4] = {0};

  convertBackToDecimal(firstAddress,outAdd);

  for(int i=0;i<4;i++){
    cout<<(int)outAdd[i];
    if(i != 3) cout<<".";
  }
}
void findTheLastAdd(){
  // cidr > 0
  int toflip = (32-cidr);
  uint32_t compMask = 1U << toflip ;
  compMask-=1;

  uint32_t orgAdd = convertIptoDecimal();

  uint32_t lastAddress = orgAdd | compMask;

  uint8_t outAdd[4] = {0};
  convertBackToDecimal(lastAddress,outAdd);

  for(int i=0;i<4;i++){
    cout<<(int)outAdd[i];
    if(i != 3) cout<<".";
  }
}

int main(){
  // convertIptoDecimal();
  findTheFirstAdd();
  cout<<endl;
  findTheLastAdd();
  return 0;
}


// Program 5: Two Processes Interacting with each other - Server-Client program
// Server.py
import socket

server_socket = socket.socket(socket.AF_INET,socket.SOCK_STREAM)

HOST = "127.0.0.24"
PORT = 8000

server_socket.bind((HOST,PORT))

server_socket.listen(5)

print("Waiting for client!")

client_socket, client_address = server_socket.accept()

print("Connected to:",client_address)

message = "Hello From Server"

client_socket.sendall(message.encode())

client_socket.close()
server_socket.close()

// Client.py
import socket

client_socket = socket.socket(socket.AF_INET,socket.SOCK_STREAM)

HOST = "127.0.0.24"
PORT = 8000

client_socket.connect((HOST,PORT))

print("Connection Successful")

receivedBytes = client_socket.recv(1024)

message = receivedBytes.decode()

print("Server Said: ",message)

client_socket.close()


// Program 6: Single Server and Multiple Clients interaction program
// Server.py
import socket

server_socket = socket.socket(socket.AF_INET,socket.SOCK_STREAM)

HOST = "127.0.0.24"
PORT = 8000

server_socket.bind((HOST,PORT))

server_socket.listen(5)

i=0

while i < 2:
 print("Waiting for client!")
 client_socket, client_address = server_socket.accept()

 print("Connected to:",client_address)

 message = "Hello From Server"

 client_socket.sendall(message.encode())

 client_socket.close()
 i+=1

server_socket.close()

// Client2.py
import socket

client_socket = socket.socket(socket.AF_INET,socket.SOCK_STREAM)

HOST = "127.0.0.24"
PORT = 8000

client_socket.connect((HOST,PORT))

print("Client2: Connection Successful")

recvBytes = client_socket.recv(1024)

print("Server Said:",recvBytes.decode())

client_socket.close()

// Client.py
import socket

client_socket = socket.socket(socket.AF_INET,socket.SOCK_STREAM)

HOST = "127.0.0.24"
PORT = 8000

client_socket.connect((HOST,PORT))

print("Client1: Connection Successful")

receivedBytes = client_socket.recv(1024)

message = receivedBytes.decode()

print("Server Said: ",message)

client_socket.close()


// Program 7: One Client talks to another Client via the Server Program
// Server.py
import socket

server_socket = socket.socket(socket.AF_INET,socket.SOCK_STREAM)

HOST = "127.0.0.24"
PORT = 8000

server_socket.bind((HOST,PORT))

server_socket.listen(5)

# Receive Data from Client 1
client1_socket,client1_address = server_socket.accept()

recvBytes = client1_socket.recv(1024)

#Send Data to Client 2
client2_socket,client2_address = server_socket.accept()

client2_socket.sendall(recvBytes)

client1_socket.close()
client2_socket.close()
server_socket.close()

// Client.py
import socket

client_socket = socket.socket(socket.AF_INET,socket.SOCK_STREAM)

HOST = "127.0.0.24"
PORT = 8000

client_socket.connect((HOST,PORT))

print("Client1: Connection Successful")

messageFromClient1 = "Hello, this is Client 1"

client_socket.sendall(messageFromClient1.encode())

client_socket.close()

// Client2.py
import socket

client_socket = socket.socket(socket.AF_INET,socket.SOCK_STREAM)

HOST = "127.0.0.24"
PORT = 8000

client_socket.connect((HOST,PORT))

print("Client2: Connection Successful")

recvBytes = client_socket.recv(1024)

print("Client1 Said:",recvBytes.decode())

client_socket.close()


// Program 8: One Client interacts with another Client through the Server by using encryption and decryption
// Server.py
import socket

server_socket = socket.socket(socket.AF_INET,socket.SOCK_STREAM)

HOST = "127.0.0.24"
PORT = 8000

server_socket.bind((HOST,PORT))

server_socket.listen(5)

# Receive Data from Client 1
client1_socket,client1_address = server_socket.accept()

recvBytes = client1_socket.recv(1024)

#Send Data to Client 2
client2_socket,client2_address = server_socket.accept()

client2_socket.sendall(recvBytes)

client1_socket.close()
client2_socket.close()
server_socket.close()

// Client.py
import socket

client_socket = socket.socket(socket.AF_INET,socket.SOCK_STREAM)

HOST = "127.0.0.24"
PORT = 8000

client_socket.connect((HOST,PORT))

print("Client1: Connection Successful")

messageFromClient1 = "This is an Enrypted Message"

shift = 3
#using Caesar Cipher Encryption policy
def encryptMessage():
  messageToSent = ""
  for i in messageFromClient1:
    if(i==' '): messageToSent += ' '
    if(ord(i) >= ord('A') and ord(i)<=ord('Z')):
        messageToSent += chr(ord('A') + (ord(i)-ord('A')+shift)%26)
    if(ord(i) >= ord('a') and ord(i)<=ord('z')):
             messageToSent += chr(ord('a') + (ord(i)-ord('a')+shift)%26)

  return messageToSent

message = encryptMessage()

client_socket.sendall(message.encode())

client_socket.close()

// Client2.py
import socket

client_socket = socket.socket(socket.AF_INET,socket.SOCK_STREAM)

HOST = "127.0.0.24"
PORT = 8000

client_socket.connect((HOST,PORT))

print("Client2: Connection Successful")

recvBytes = client_socket.recv(1024)

shift = 3
def decryptMessage(msg):
  decodedMessage = ""
  for i in msg:
    if(i == ' '): decodedMessage += ' '
    if(ord(i) >= ord('A') and ord(i)<=ord('Z')):
       decodedMessage += chr(ord('A') + (ord(i)-ord('A')-shift + 26)%26)
    if(ord(i) >= ord('a') and ord(i)<=ord('z')):
       decodedMessage += chr(ord('a') + (ord(i)-ord('a')-shift + 26)%26)

  return decodedMessage

message = decryptMessage(recvBytes.decode())

print("Client1 Said:",message)

client_socket.close()
