// ==================== PROGRAM 1: Caesar Cipher ====================
// Program 1: Caesar Cipher
#include <iostream>
#include <string>
using namespace std;

string caesar(const string &text, int shift) {
    string result = text;
    shift = ((shift % 26) + 26) % 26;          // handle negative shifts
    for (char &c : result) {
        if (isupper(c))
            c = (c - ’A’ + shift) % 26 + ’A’;
        else if (islower(c))
            c = (c - ’a’ + shift) % 26 + ’a’;
    }
    return result;
}

int main() {
    string text;
    int key;

       cout << "Abdul Ahad Khan (24BCD002)" << endl;
       cout << "---- Caesar Cipher ----" << endl;
       cout << "Enter plaintext : ";
       getline(cin, text);
       cout << "Enter shift key : ";
       cin >> key;

       string cipher = caesar(text, key);
       cout << "Cipher text     : " << cipher << endl;
       cout << "Decrypted text : " << caesar(cipher, -key) << endl;
       return 0;
}

// ==================== PROGRAM 2: Vigenere Cipher ====================
// Program 2: Vigenere Cipher
#include <iostream>
#include <string>
using namespace std;

string vigenere(const string &text, const string &key, bool encrypt) {
    string result = text;
    int k = 0;
    for (char &c : result) {
        if (!isalpha(c)) continue;                       // keep spaces/punctuation
        int shift = toupper(key[k % key.size()]) - ’A’;
        if (!encrypt) shift = 26 - shift;
        char base = isupper(c) ? ’A’ : ’a’;
        c = (c - base + shift) % 26 + base;
        k++;                                             // advance key only on letters
    }
    return result;
}

int main() {
    string text, key;

       cout << "Abdul Ahad Khan (24BCD002)" << endl;
       cout << "---- Vigenere Cipher ----" << endl;
       cout << "Enter plaintext : ";
       getline(cin, text);
       cout << "Enter keyword   : ";
       cin >> key;

       string cipher = vigenere(text, key, true);
       cout << "Cipher text     : " << cipher << endl;
       cout << "Decrypted text : " << vigenere(cipher, key, false) << endl;
       return 0;
}

// ==================== PROGRAM 3: Playfair Cipher ====================
// Program 3: Playfair Cipher
#include <iostream>
#include <string>
using namespace std;

char matrix[5][5];

void buildMatrix(string key) {
    bool used[26] = {false};
    used[’J’ - ’A’] = true;                  // I and J share a cell
    string seq = "";
    for (char c : key) {
        c = toupper(c);
        if (c == ’J’) c = ’I’;
        if (isalpha(c) && !used[c - ’A’]) { used[c - ’A’] = true; seq += c; }
    }
    for (char c = ’A’; c <= ’Z’; c++)
        if (!used[c - ’A’]) { used[c - ’A’] = true; seq += c; }
    for (int i = 0; i < 25; i++) matrix[i / 5][i % 5] = seq[i];
}

void findPos(char c, int &r, int &col) {
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            if (matrix[i][j] == c) { r = i; col = j; return; }
}

string prepare(const string &text) {
    string s = "", out = "";
    for (char c : text) {
        c = toupper(c);
        if (c == ’J’) c = ’I’;
        if (isalpha(c)) s += c;
    }
    for (size_t i = 0; i < s.size();) {
        char a = s[i];
        char b = (i + 1 < s.size()) ? s[i + 1] : (a == ’X’ ? ’Q’ : ’X’);
        if (a == b) { b = (a == ’X’) ? ’Q’ : ’X’; i += 1; }
        else if (i + 1 < s.size()) i += 2;
        else i += 1;
        out += a; out += b;
    }
    return out;
}

string process(const string &text, int dir) {          // dir = +1 encrypt, -1 decrypt
    string out = "";
    for (size_t i = 0; i < text.size(); i += 2) {

         int r1, c1, r2, c2;
         findPos(text[i], r1, c1);
         findPos(text[i + 1], r2, c2);
         if (r1 == r2) {                                // same row
             c1 = (c1 + dir + 5) % 5; c2 = (c2 + dir + 5) % 5;
         } else if (c1 == c2) {                         // same column
             r1 = (r1 + dir + 5) % 5; r2 = (r2 + dir + 5) % 5;
         } else {                                       // rectangle
             swap(c1, c2);
         }
         out += matrix[r1][c1];
         out += matrix[r2][c2];
    }
    return out;
}

int main() {
    string key, text;

    cout << "Abdul Ahad Khan (24BCD002)" << endl;
    cout << "---- Playfair Cipher ----" << endl;
    cout << "Enter key       : ";
    getline(cin, key);
    cout << "Enter plaintext : ";
    getline(cin, text);

    buildMatrix(key);
     cout << "\nKey matrix (I/J combined):" << endl;
     for (int i = 0; i < 5; i++) {
         cout << "    ";
         for (int j = 0; j < 5; j++) cout << matrix[i][j] << ’ ’;
         cout << endl;
     }

    string prepared = prepare(text);
    string cipher = process(prepared, 1);
    cout << "\nPrepared text   : " << prepared << endl;
    cout << "Cipher text     : " << cipher << endl;
    cout << "Decrypted text : " << process(cipher, -1) << endl;
    return 0;
}

// ==================== PROGRAM 4: Cyclic Redundancy Check (CRC) ====================
// Program 4: Cyclic Redundancy Check (CRC)
#include <iostream>
#include <string>
using namespace std;

// Modulo-2 division; returns remainder (length = generator length - 1)
string mod2div(string dividend, const string &divisor) {
    int n = divisor.size();
    for (size_t i = 0; i + n <= dividend.size(); i++) {
        if (dividend[i] == ’1’)
            for (int j = 0; j < n; j++)
                dividend[i + j] = (dividend[i + j] == divisor[j]) ? ’0’ : ’1’;
    }
    return dividend.substr(dividend.size() - (n - 1));
}

int main() {
    string data, gen;

    cout << "Abdul Ahad Khan (24BCD002)" << endl;
    cout << "---- Cyclic Redundancy Check ----" << endl;
    cout << "[Sender]" << endl;
    cout << "Enter data bits         : ";
    cin >> data;
    cout << "Enter generator polynomial bits : ";
    cin >> gen;

    string padded = data + string(gen.size() - 1, ’0’);
    string crc = mod2div(padded, gen);
    string codeword = data + crc;
    cout << "Padded data             : " << padded << endl;
    cout << "CRC (remainder)         : " << crc << endl;
    cout << "Transmitted codeword    : " << codeword << endl;

    char again = ’y’;
    cout << "\n[Receiver]" << endl;
    while (again == ’y’ || again == ’Y’) {
        string received;
        cout << "Enter received codeword : ";
        cin >> received;
        string rem = mod2div(received, gen);
        cout << "Remainder               : " << rem << endl;
        if (rem.find(’1’) == string::npos)
             cout << "Result                  : No error detected." << endl;
        else
             cout << "Result                  : Error detected in received data!" << endl;
        cout << "Check another codeword? (y/n) : ";
        cin >> again;

       }
       return 0;
}

// ==================== PROGRAM 5: TCP Message on the Same Device ====================
// Program 5 (Server): send a message to a client on the same device (TCP)
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 8080

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) { perror("socket"); return 1; }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (sockaddr *)&address, sizeof(address)) < 0) { perror("bind"); return
     1; }
    listen(server_fd, 3);
    cout << "[Server] Listening on port " << PORT << "..." << endl;

    socklen_t len = sizeof(address);
    int client_fd = accept(server_fd, (sockaddr *)&address, &len);
    cout << "[Server] Client connected." << endl;

    const char *message = "Hello Client! This message is sent from the Server.";
    send(client_fd, message, strlen(message), 0);
    cout << "[Server] Message sent: " << message << endl;

    close(client_fd);
    close(server_fd);
    return 0;
}

// Program 5 (Client): receive the message sent by the server (TCP)
#include <iostream>
#include <cstring>
#include <unistd.h>

#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 8080

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;

       int sock = socket(AF_INET, SOCK_STREAM, 0);
       sockaddr_in server{};
       server.sin_family = AF_INET;
       server.sin_port = htons(PORT);
       inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

      if (connect(sock, (sockaddr *)&server, sizeof(server)) < 0) { perror("connect"); return
      1; }
      cout << "[Client] Connected to server." << endl;

       char buffer[1024] = {0};
       int n = recv(sock, buffer, sizeof(buffer) - 1, 0);
       if (n > 0) cout << "[Client] Message from server: " << buffer << endl;

       close(sock);
       return 0;
}

// ==================== PROGRAM 6: TCP Messages to Multiple Clients ====================
// Program 6 (Server): send a message to multiple clients (TCP)
#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 8081
#define NUM_CLIENTS 3

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (sockaddr *)&address, sizeof(address)) < 0) { perror("bind"); return
     1; }
    listen(server_fd, NUM_CLIENTS);
    cout << "[Server] Waiting for " << NUM_CLIENTS << " clients on port " << PORT << "..."
    <<
             endl;

    for (int i = 1; i <= NUM_CLIENTS; i++) {
        sockaddr_in client{};
        socklen_t len = sizeof(client);
        int client_fd = accept(server_fd, (sockaddr *)&client, &len);
        cout << "[Server] Client " << i << " connected (port "
             << ntohs(client.sin_port) << ")" << endl;

         string msg = "Hello Client " + to_string(i) + "! This message is sent from the
    Server.";
         send(client_fd, msg.c_str(), msg.size(), 0);
         cout << "[Server] Message sent to Client " << i << endl;
         close(client_fd);
    }

    cout << "[Server] Message delivered to all clients. Shutting down." << endl;
    close(server_fd);
    return 0;

}

// Program 6 (Client): receive the message sent by the server (TCP)
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 8081

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;

       int sock = socket(AF_INET, SOCK_STREAM, 0);
       sockaddr_in server{};
       server.sin_family = AF_INET;
       server.sin_port = htons(PORT);
       inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

      if (connect(sock, (sockaddr *)&server, sizeof(server)) < 0) { perror("connect"); return
      1; }
      cout << "[Client] Connected to server." << endl;

       char buffer[1024] = {0};
       int n = recv(sock, buffer, sizeof(buffer) - 1, 0);
       if (n > 0) cout << "[Client] Message from server: " << buffer << endl;

       close(sock);
       return 0;
}

// ==================== PROGRAM 7: UDP Echo Client and Server ====================
// Program 7 (Server): UDP echo server
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 9090

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in server{}, client{};
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(sockfd, (sockaddr *)&server, sizeof(server)) < 0) { perror("bind"); return 1; }
    cout << "[UDP Server] Waiting for messages on port " << PORT << "..." << endl;

    char buffer[1024];
    socklen_t len = sizeof(client);
    while (true) {
        int n = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0, (sockaddr *)&client, &len);
        buffer[n] = ’\0’;
        cout << "[UDP Server] Received : " << buffer << endl;
        sendto(sockfd, buffer, n, 0, (sockaddr *)&client, len);   // echo back
        cout << "[UDP Server] Echoed back to client." << endl;
    }
    close(sockfd);
    return 0;
}

// Program 7 (Client): UDP echo client
#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 9090

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;

       int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
       sockaddr_in server{};
       server.sin_family = AF_INET;
       server.sin_port = htons(PORT);
       inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

       string msg;
       char buffer[1024];
       while (true) {
           cout << "Enter message (type ’exit’ to quit): ";
           getline(cin, msg);
           if (msg == "exit" || cin.eof()) break;

           sendto(sockfd, msg.c_str(), msg.size(), 0, (sockaddr *)&server, sizeof(server));
           int n = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0, nullptr, nullptr);
           buffer[n] = ’\0’;
           cout << "Echo from server : " << buffer << endl;
       }
       close(sockfd);
       return 0;
}

// ==================== PROGRAM 8: Counting Ones in a UDP Message ====================
// Program 8 (Server): UDP server that counts the number of ones in a binary message
#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 9091

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in server{}, client{};
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(sockfd, (sockaddr *)&server, sizeof(server)) < 0) { perror("bind"); return 1; }
    cout << "[UDP Server] Waiting for binary messages on port " << PORT << "..." << endl;

    char buffer[1024];
    socklen_t len = sizeof(client);
    while (true) {
        int n = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0, (sockaddr *)&client, &len);
        buffer[n] = ’\0’;
        string msg(buffer);
        cout << "[UDP Server] Received binary message : " << msg << endl;

         int ones = 0;
         bool valid = !msg.empty();
         for (char c : msg) {
             if (c == ’1’) ones++;
             else if (c != ’0’) valid = false;
         }

         string reply = valid ? "Number of ones = " + to_string(ones)
                              : "Invalid binary message!";
         sendto(sockfd, reply.c_str(), reply.size(), 0, (sockaddr *)&client, len);
         cout << "[UDP Server] Reply sent : " << reply << endl;
    }
    close(sockfd);
    return 0;
}

// Program 8 (Client): UDP client that sends a binary message to the server
#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 9091

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;

       int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
       sockaddr_in server{};
       server.sin_family = AF_INET;
       server.sin_port = htons(PORT);
       inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

       string msg;
       char buffer[1024];
       while (true) {
           cout << "Enter binary message (type ’exit’ to quit): ";
          getline(cin, msg);
          if (msg == "exit" || cin.eof()) break;

          sendto(sockfd, msg.c_str(), msg.size(), 0, (sockaddr *)&server, sizeof(server));
          int n = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0, nullptr, nullptr);
          buffer[n] = ’\0’;
          cout << "Server reply : " << buffer << endl;
       }
       close(sockfd);
       return 0;
}

// ==================== PROGRAM 9: Text File Transfer over TCP ====================
// Program 9 (Server): receive a text file sent by the client (TCP)
#include <iostream>
#include <fstream>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 8082

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (sockaddr *)&address, sizeof(address)) < 0) { perror("bind"); return
     1; }
    listen(server_fd, 3);
    cout << "[Server] Waiting for a client on port " << PORT << "..." << endl;

    socklen_t len = sizeof(address);
    int client_fd = accept(server_fd, (sockaddr *)&address, &len);
    cout << "[Server] Client connected." << endl;

    string content;
    char buffer[1024];
    int n;
    while ((n = recv(client_fd, buffer, sizeof(buffer), 0)) > 0)
        content.append(buffer, n);

    ofstream out("server_copy.txt");
    out << content;
    out.close();

    cout << "[Server] Received " << content.size() << " bytes. File content:" << endl;
    cout << "------------------------------------------" << endl;
    cout << content;
    cout << "------------------------------------------" << endl;
    cout << "[Server] File saved as server_copy.txt" << endl;

    close(client_fd);
    close(server_fd);
    return 0;
}

// Program 9 (Client): read a text file and send it to the server (TCP)
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 8082

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;

    string filename;
    cout << "Enter name of the text file to send: ";
    getline(cin, filename);

    ifstream file(filename);
    if (!file) { cout << "[Client] Cannot open file: " << filename << endl; return 1; }
    stringstream ss;
    ss << file.rdbuf();
    string content = ss.str();

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    if (connect(sock, (sockaddr *)&server, sizeof(server)) < 0) { perror("connect"); return
    1; }
    cout << "[Client] Connected to server." << endl;

    send(sock, content.c_str(), content.size(), 0);
    cout << "[Client] File ’" << filename << "’ sent (" << content.size() << " bytes)." <<
    endl;

    close(sock);
    return 0;
}

// ==================== PROGRAM 10: Client IDs and Session Logging ====================
// Program 10 (Server): multi-client server with unique client IDs and join/leave times
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <ctime>
#include <csignal>
#include <unistd.h>
#include <poll.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 8083

struct Session { string id, joined, left; bool active; };
vector<Session> sessions;
mutex mtx;
volatile sig_atomic_t stopFlag = 0;

string currentTime() {
    time_t t = time(nullptr);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&t));
    return buf;
}

bool readLine(int fd, string &line) {
    line.clear();
    char c;
    while (true) {
        if (recv(fd, &c, 1, 0) <= 0) return false;
        if (c == ’\n’) return true;
        if (c != ’\r’) line += c;
    }
}

void sendLine(int fd, const string &s) {
    string m = s + "\n";
    send(fd, m.c_str(), m.size(), 0);
}

void handleClient(int fd) {
    string id;

    if (!readLine(fd, id) || id.empty()) { close(fd); return; }

    size_t idx = 0;
    {
        lock_guard<mutex> lock(mtx);
        for (auto &s : sessions)
            if (s.id == id && s.active) {
                sendLine(fd, "ERROR: Client ID ’" + id + "’ is already in use.");
                cout << "[REJECT] Duplicate ID ’" << id << "’ refused." << endl;
                close(fd);
                return;
            }
        sessions.push_back({id, currentTime(), "-", true});
        idx = sessions.size() - 1;
        cout << "[JOIN ] " << id << " joined at " << sessions[idx].joined << endl;
        sendLine(fd, "WELCOME " + id + "! You joined at " + sessions[idx].joined);
    }

    string msg;
    while (readLine(fd, msg) && msg != "exit") {
        {
            lock_guard<mutex> lock(mtx);
            cout << "[REQ ] " << id << " : " << msg << endl;
        }
        // response goes ONLY to the client that made the request
        sendLine(fd, "Server -> " + id + ": ’" + msg + "’ received (" +
                     to_string(msg.size()) + " chars)");
    }

    lock_guard<mutex> lock(mtx);
    sessions[idx].left = currentTime();
    sessions[idx].active = false;
    cout << "[LEAVE] " << id << " left at " << sessions[idx].left << endl;
    close(fd);
}

void onSignal(int) { stopFlag = 1; }

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    if (bind(server_fd, (sockaddr *)&address, sizeof(address)) < 0) { perror("bind"); return
     1; }
    listen(server_fd, 10);
    cout << "[Server] Multi-client server running on port " << PORT

         << " (Ctrl+C to stop)" << endl;

    struct sigaction sa{};
    sa.sa_handler = onSignal;
    sigaction(SIGINT, &sa, nullptr);

    while (!stopFlag) {
        pollfd p{server_fd, POLLIN, 0};
        if (poll(&p, 1, 300) > 0) {
            int cfd = accept(server_fd, nullptr, nullptr);
            if (cfd >= 0) thread(handleClient, cfd).detach();
        }
    }

    lock_guard<mutex> lock(mtx);
    cout << "\n[Server] Shutting down. Client session log:" << endl;
    cout << left << setw(10) << "Client ID" << setw(22) << "Joined At"
         << setw(22) << "Left At" << endl;
    for (auto &s : sessions)
        cout << left << setw(10) << s.id << setw(22) << s.joined
              << setw(22) << s.left << endl;
    close(server_fd);
    return 0;
}

// Program 10 (Client): client identified by a unique ID
#include <iostream>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 8083

bool readLine(int fd, string &line) {
    line.clear();
    char c;
    while (true) {
        if (recv(fd, &c, 1, 0) <= 0) return false;
        if (c == ’\n’) return true;
        if (c != ’\r’) line += c;
    }
}

void sendLine(int fd, const string &s) {
    string m = s + "\n";
    send(fd, m.c_str(), m.size(), 0);
}

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;

      int sock = socket(AF_INET, SOCK_STREAM, 0);
      sockaddr_in server{};
      server.sin_family = AF_INET;
      server.sin_port = htons(PORT);
      inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);
      if (connect(sock, (sockaddr *)&server, sizeof(server)) < 0) { perror("connect"); return
      1; }

       string id, reply, msg;
       cout << "Enter your unique client ID: ";
       getline(cin, id);
       sendLine(sock, id);

       readLine(sock, reply);
       cout << reply << endl;
       if (reply.rfind("ERROR", 0) == 0) { close(sock); return 1; }

       while (true) {
           cout << "Enter request (type ’exit’ to leave): ";
           if (!getline(cin, msg)) msg = "exit";
           sendLine(sock, msg);
           if (msg == "exit") break;
           if (!readLine(sock, reply)) break;
           cout << reply << endl;
       }
       cout << "Disconnected from server." << endl;
       close(sock);
       return 0;
}

// ==================== PROGRAM 11: Multi-Client File Storage ====================
// Program 11 (Server): receive a file from every client and store it under a unique name
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <atomic>
#include <csignal>
#include <unistd.h>
#include <poll.h>
#include <sys/stat.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 8084

atomic<int> counter(0);
vector<string> saved;
mutex mtx;
volatile sig_atomic_t stopFlag = 0;

bool readLine(int fd, string &line) {
    line.clear();
    char c;
    while (true) {
        if (recv(fd, &c, 1, 0) <= 0) return false;
        if (c == ’\n’) return true;
        if (c != ’\r’) line += c;
    }
}

void handleClient(int fd, int port) {
    string fname;
    if (!readLine(fd, fname)) { close(fd); return; }
    fname = fname.substr(fname.find_last_of(’/’) + 1);          // keep only the base name

    int n = ++counter;                                           // unique client number
    string stored = "client" + to_string(n) + "_" + fname;       // unique stored name

    ofstream out("received_files/" + stored, ios::binary);
    char buf[1024];
    int r;
    long total = 0;
    while ((r = recv(fd, buf, sizeof(buf), 0)) > 0) {
        out.write(buf, r);

        total += r;
    }
    out.close();

    {
        lock_guard<mutex> lock(mtx);
        saved.push_back(stored);
        cout << "[Server] Client " << n << " (port " << port << ") sent ’" << fname
             << "’ (" << total << " bytes) -> saved as " << stored << endl;
    }
    string ack = "File stored on server as: " + stored + "\n";
    send(fd, ack.c_str(), ack.size(), 0);
    close(fd);
}

void onSignal(int) { stopFlag = 1; }

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;
    mkdir("received_files", 0777);

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    if (bind(server_fd, (sockaddr *)&address, sizeof(address)) < 0) { perror("bind"); return
     1; }
    listen(server_fd, 10);
    cout << "[Server] File server running on port " << PORT << " (Ctrl+C to stop)" << endl;

    struct sigaction sa{};
    sa.sa_handler = onSignal;
    sigaction(SIGINT, &sa, nullptr);

    while (!stopFlag) {
        pollfd p{server_fd, POLLIN, 0};
        if (poll(&p, 1, 300) > 0) {
            sockaddr_in c{};
            socklen_t len = sizeof(c);
            int cfd = accept(server_fd, (sockaddr *)&c, &len);
            if (cfd >= 0) thread(handleClient, cfd, ntohs(c.sin_port)).detach();
        }
    }

    lock_guard<mutex> lock(mtx);
    cout << "\n[Server] Shutting down. Files stored: " << saved.size() << endl;
    for (auto &s : saved) cout << "   received_files/" << s << endl;
    close(server_fd);
    return 0;
}

// Program 11 (Client): send a file to the server
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 8084

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;

    string filename;
    cout << "Enter name of the file to send: ";
    getline(cin, filename);

    ifstream file(filename, ios::binary);
    if (!file) { cout << "[Client] Cannot open file: " << filename << endl; return 1; }
    stringstream ss;
    ss << file.rdbuf();
    string content = ss.str();

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);
    if (connect(sock, (sockaddr *)&server, sizeof(server)) < 0) { perror("connect"); return
    1; }

    string header = filename + "\n";                 // first line = file name
    send(sock, header.c_str(), header.size(), 0);
    send(sock, content.c_str(), content.size(), 0);
    shutdown(sock, SHUT_WR);                         // tell server the file has ended
    cout << "[Client] File sent (" << content.size() << " bytes)." << endl;

    char buffer[256] = {0};
    int n = recv(sock, buffer, sizeof(buffer) - 1, 0);
    if (n > 0) cout << "[Server says] " << buffer;

    close(sock);
    return 0;
}

// ==================== PROGRAM 12: Messaging a Selected Client ====================
// Program 12 (Server): many active clients; server can message one selected client
#include <iostream>
#include <sstream>
#include <string>
#include <map>
#include <thread>
#include <mutex>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 8085

map<int, int> clients;            // client id -> socket
mutex mtx;
int nextId = 1;

void sendLine(int fd, const string &s) {
    string m = s + "\n";
    send(fd, m.c_str(), m.size(), 0);
}

void watchClient(int id, int fd) {               // detects when a client disconnects
    char buf[256];
    while (recv(fd, buf, sizeof(buf), 0) > 0) {}
    lock_guard<mutex> lock(mtx);
    clients.erase(id);
    close(fd);
    cout << "[-] Client " << id << " disconnected." << endl;
}

void acceptLoop(int server_fd) {
    while (true) {
        sockaddr_in c{};
        socklen_t len = sizeof(c);
        int fd = accept(server_fd, (sockaddr *)&c, &len);
        if (fd < 0) continue;
        lock_guard<mutex> lock(mtx);
        int id = nextId++;
        clients[id] = fd;
        cout << "[+] Client " << id << " connected (port " << ntohs(c.sin_port) << ")" <<
    endl;
        sendLine(fd, "Connected to server. Your client ID is " + to_string(id));
        thread(watchClient, id, fd).detach();
    }
}

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    if (bind(server_fd, (sockaddr *)&address, sizeof(address)) < 0) { perror("bind"); return
     1; }
    listen(server_fd, 10);
    cout << "[Server] Running on port " << PORT << endl;
    cout << "Commands: list | send <client id> <message> | quit" << endl;

    thread(acceptLoop, server_fd).detach();

    string line;
    while (getline(cin, line)) {
        istringstream iss(line);
        string cmd;
        iss >> cmd;

        if (cmd == "list") {
            lock_guard<mutex> lock(mtx);
            cout << "Active clients (" << clients.size() << "):";
            for (auto &c : clients) cout << " " << c.first;
            cout << endl;
        } else if (cmd == "send") {
            int id;
            string msg;
            iss >> id;
            getline(iss, msg);
            if (!msg.empty()) msg.erase(0, 1);              // remove leading space
            lock_guard<mutex> lock(mtx);
            if (clients.count(id)) {
                sendLine(clients[id], "Server says: " + msg);
                cout << "[Server] Message sent to Client " << id << endl;
            } else {
                cout << "[!] No active client with ID " << id << endl;
            }
        } else if (cmd == "quit") {
            lock_guard<mutex> lock(mtx);
            for (auto &c : clients) close(c.second);
            cout << "[Server] Closing all connections. Bye!" << endl;
            break;
        } else if (!cmd.empty()) {
            cout << "Unknown command." << endl;
        }
    }

    close(server_fd);
    return 0;
}

// Program 12 (Client): stays connected and prints messages sent by the server
#include <iostream>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 8085

bool readLine(int fd, string &line) {
    line.clear();
    char c;
    while (true) {
        if (recv(fd, &c, 1, 0) <= 0) return false;
        if (c == ’\n’) return true;
        if (c != ’\r’) line += c;
    }
}

int main() {
    cout << "Abdul Ahad Khan (24BCD002)" << endl;

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);
    if (connect(sock, (sockaddr *)&server, sizeof(server)) < 0) { perror("connect"); return
    1; }

    string line;
    while (readLine(sock, line))
        cout << "[Client] " << line << endl;

    cout << "[Client] Server closed the connection." << endl;
    close(sock);
    return 0;
}
