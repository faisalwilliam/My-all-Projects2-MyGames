// Labyrinten.cpp
 // declared och initiolized av två variabler h,b
//ritad mellan 12 Dubbla (LGT) tecknet och deras koder

 #include <iostream>
 #include <stdlib.h>
 #include <time.h>
 using namespace std;
 int main() {
 srand(time(0)); // Initiera slumpmässiga
 int randNo = 0;
 int h = 20, b = 50; // Default höjd and bredd värde
 cout << "\n\tAnge Labyrintens bredd:(50)";
 cin >> b; // Input labyrinten berdd
 cout << "\n\tAnge Labyrintens höjd:(20)";
 cin >> h; // Input labyrinten höjd
 cout << "\n";
 cout << "\t" << endl;
 for (int i = 1; i <= h; i++) { // Loop genom varje row
 cout << "\n\t";
 for (int j = 1; j <= b; j++) { // Loop genom varje  kolumn
 randNo = rand() % 12; // loop ett slumptal mellan 0 och 11
 if (randNo == 1) {
 cout << "\u2563"; // 185 ╣
 }
 else if (randNo == 2) {
 cout << "\u2551"; // 186 ║
 }
 else if (randNo == 3) {
 cout << "\u2557"; // 187 ╗
 }
 else if (randNo == 4) {
 cout << "\u255D"; // 188 ╝
 }
 else if (randNo == 5) {
 cout << "\u256C"; // 206 ╬
 }
 else if (randNo == 6) {
 cout << "\u2550"; // 205 ═
 }
 else if (randNo == 7) {
 cout << "\u2560"; // 204 ╠
 }
 else if (randNo == 8) {
 cout << "\u2566"; // 203 ╦
 }
 else if (randNo == 9) {
 cout << "\u2569"; // 202 ╩
 }
 else if (randNo == 10) {
 cout << "\u2554"; // 201 ╔
 }
 else if (randNo == 11) {
 cout << "\u256C"; // 206 ╬
 }
 else {
 cout << ' '; // Print nothing if randNo is not 1-11
 }
 }
 }
 }