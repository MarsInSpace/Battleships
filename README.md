# Battleships (C++)

A terminal-based C++ implementation of the game 'Battleships'.  
This is an assignment for the Softwareentwicklung lecture for the Bachelor Duales Studium Industrielle Elektrotechnik in the first semester at HWR Berlin.

---

## Compile and Play

### On macOS / Linux
Open your terminal in the project directory and run:

* **Compile with:**
  ```bash
  g++ -std=c++20 main.cpp board.cpp ships.cpp turns.cpp -o battleships.out
  ```
* **Play with:**
  ```bash
  ./battleships.out
  ```

### On Windows
#### 1. Prerequisites
Ensure you have a C++ compiler (such as MinGW/GCC) installed and added to your Windows PATH. 

#### 2. Compile and Run
Open the project folder, right-click an empty space, and select **Open in Terminal** (or **Open PowerShell window here**), then run:

* **Compile with:**
  ```powershell
  g++ -std=c++20 main.cpp board.cpp ships.cpp turns.cpp -o battleships.exe
  ```
* **Play with:**
  ```powershell
  .\battleships.exe
  ```

---

## Project Structure

* `main.cpp` – Entry point and main game loop.
* `board.cpp` – Board initialization and display logic.
* `ships.cpp` – Ship placement logic and adjacency rule enforcement.
* `turns.cpp` – Turn management, attack handling, and win/loss condition checks.

---

## AI Usage Disclosure

The following AI tools were used during development for brainstorming, refactoring, and debugging:

1. **Brainstorming Coordinate Data Types (Gemini)**
   * **Usage:** Explored options for handling user coordinate inputs. I decided to read input as a `string`, split it into two `char` values, and convert them into `unsigned short` integers for grid indexing.

2. **Refactoring into Multiple Files (Cursor)**
   * **Usage:** Asked for structural suggestions to break down the codebase into several files so `main.cpp` wouldn't become overly long, resulting in the separation into `board`, `ships`, and `turns` files.
   * **Prompt:** *"I should separate the code into different files to keep the main file from getting too long, how would you suggest to do that?"*

3. **Debugging Ship Adjacency Rules (Cursor)**
   * **Usage:** Used to identify a logic bug where ships were ignoring adjacent ship boundaries during placement.
   * **Prompt:** *"I am placing the ships now, but they are not taking eachother into account when getting placed, they are not supposed to be touching eachother. Can you help me debug whats going wrong?"*

4. **Debugging Input Validation (Cursor)**
   * **Usage:** Used to troubleshoot a false-positive out-of-bounds check on valid board coordinates.
   * **Prompt:** *"I am having an issue with the validateInput, it seems to be giving me the coordinate out of bounds warning even if I input coordinates that for sure exist on my board. could you please check what I am missing?"*
