# Oxyzen Programming Language

Oxyzen is an experimental programming language currently in its **early development stage** .  
It is being designed to run on **Linux** and focuses on compiling down to raw assembly before producing binaries.

Right now, Oxyzen supports very basic operations such as:
- `exit`
- `return`

The long-term vision is to grow this into a functional language with a proper compiler toolchain.

---

## Project Structure

- `.oxy` → Source code files written in Oxyzen.
- `CMakeLists.txt` → Build system (using **CMake**).
- `out.asm` → Generated assembly output.
- `out.o` → Object file (compiled via **nasm**).
- `out` → Final executable binary.

Example source file:
```
test.oxy
```

---

## 🔨 Build & Run

### Requirements
- **CMake**
- **NASM** (Netwide Assembler)
- **ld** (GNU Linker)
- Linux environment

### Steps
1. Configure and build the project with CMake:
   ```bash
   cmake -S . -B build
   cmake --build build
   ```

2. The compiler will generate an intermediate assembly file (`out.asm`).  
   Convert this into an object file:
   ```bash
   nasm -felf64 out.asm -o out.o
   ```

3. Link the object file into a binary:
   ```bash
   ld -o out out.o
   ```

4. Run the program:
   ```bash
   ./out
   ```

---

## ⚙️ Development

Currently, development is focused on:

- **Tokenization**: Breaking down `.oxy` source into meaningful tokens.
- **Assembly Conversion**: Mapping tokens to Linux syscalls / assembly instructions.

For reference on syscalls, we are following the Linux syscall constants:  
👉 [Linux Syscalls Reference (Chromium)](https://www.chromium.org/chromium-os/developer-library/reference/linux-constants/syscalls/)

---

## 📝 Example

Example `test.oxy` file:

```oxy
exit
```

This will compile down to assembly and exit the program with code `0`.

---

## 🔮 Roadmap

- [ ] Expand tokenization to support numbers, strings, and variables.
- [ ] Add arithmetic operations (`+`, `-`, `*`, `/`).
- [ ] Implement conditional branching and loops.
- [ ] Add standard library functions.
- [ ] Cross-platform support (Windows/macOS).

---

## 🤝 Contributing

This project is in very early stages. Contributions, ideas, and discussions are welcome!

1. Fork the repo
2. Create a new branch (`feature/my-feature`)
3. Commit your changes
4. Open a Pull Request

---

## 📜 License

GPL License.

---

## ⚡ Status

🚧 **Work In Progress** — Oxyzen is in prototyping mode and not production-ready.  
Expect frequent changes and breaking updates as the language evolves.
