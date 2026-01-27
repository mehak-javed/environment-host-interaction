
It is written assuming **Windows + Visual Studio Build Tools + Wasm3**, and it clearly states **which commands to run and from which folder**.

---

# WebAssembly Execution Environments and Host Interaction

**Windows – Wasm3 Runtime Project**

---

## Project Overview

This project demonstrates how **WebAssembly (WASM)** can be used as an **isolated execution environment** embedded inside a native **Windows host application**.

* The **host application** is written in C and embeds the **Wasm3 runtime**
* **Application logic** runs inside separate **WASM modules**
* The host controls:

  * Loading a WASM module
  * Executing exported functions
  * Unloading and replacing modules at runtime
* WASM modules **cannot directly access the OS**
* All interaction happens through **explicit host–WASM boundaries**

This demonstrates **runtime sandboxing**, **controlled interaction**, and **dynamic module replacement**.

---

## Folder Structure

The project uses the following structure:

```
C:\project
│
├─ host
│   └─ host.c
│
├─ wasm3
│   └─ source
│       ├─ wasm3.h
│       ├─ m3_env.h
│       ├─ *.c / *.h (Wasm3 runtime files)
│
└─ modules
    ├─ module1.wasm
    └─ module2.wasm
```

> ⚠️ Important:
> Do **NOT** place the project inside OneDrive folders.
> Use a normal local folder such as `C:\project` to avoid Windows security blocks.

---

## Prerequisites (Windows)

* **Windows 10 / 11**
* **Visual Studio Build Tools 2022**

  * Install **C++ build tools**
* **Developer Command Prompt for VS 2022**
* **Wasm3 source code**

  * Download from: [https://github.com/wasm3/wasm3](https://github.com/wasm3/wasm3)
* **WABT (wat2wasm)** for creating `.wasm` files

  * Download from: [https://github.com/WebAssembly/wabt/releases](https://github.com/WebAssembly/wabt/releases)

---

## Step 1: Open Developer Command Prompt

Open:

```
Developer Command Prompt for VS 2022
```

Run **as Administrator** if possible.

---

## Step 2: Compile the Host Application

### Folder to run commands from

```
C:\project\host
```

### Command

```cmd
cl /EHsc host.c ..\wasm3\source\*.c
```

### Expected Output

* Compilation messages from MSVC
* Files created in `C:\project\host`:

```
host.obj
host.exe
```

---

## Step 3: Create WASM Modules (if using .wat files)

### Folder to run commands from

```
C:\project\modules
```

### Commands

```cmd
C:\wabt\bin\wat2wasm.exe C:\project\modules\module1.wat -o C:\project\modules\module1.wasm

```

### Expected Output

```
module1.wasm
module2.wasm
```

---

## Step 4: Run the Host Application

### Folder to run command from

```
C:\project\host
```

### Command

```cmd
.\host.exe
```

### Expected Output

```
Host application running on Windows with Wasm3

Loading WASM module: ..\modules\module1.wasm
WASM module executed successfully!

Loading WASM module: ..\modules\module2.wasm
WASM module executed successfully!
```

This output demonstrates:

* WASM runtime embedded successfully
* Two different WASM modules loaded
* Runtime replacement without restarting the host

---

## Project Requirements Checklist

| Requirement                | Status |
| -------------------------- | ------ |
| Host embeds WASM runtime   | ✅      |
| WASM runs in sandbox       | ✅      |
| Host–WASM interaction      | ✅      |
| Dynamic module replacement | ✅      |
| Observable behavior change | ✅      |
| Two WASM modules           | ✅      |

---

## Key Learning Outcomes

* Understanding **execution boundaries** between host and WASM
* Embedding a **WebAssembly runtime** in a native Windows application
* Designing **controlled host–WASM interfaces**
* Replacing application logic **at runtime**
* Avoiding OS-level dependencies inside WASM

---

## Notes on Windows Security

If `host.exe` is blocked:

* Move project outside OneDrive
* Use `C:\project` or `C:\projects`
* Run from **Developer Command Prompt**
* Some systems enforce **Device Guard policies**

This is a system restriction, not a code error.

---

## References

* Wasm3 Runtime: [https://github.com/wasm3/wasm3](https://github.com/wasm3/wasm3)
* WebAssembly Toolkit (WABT): [https://github.com/WebAssembly/wabt](https://github.com/WebAssembly/wabt)
* Bytecode Alliance examples: [https://github.com/bytecodealliance](https://github.com/bytecodealliance)

---

## Conclusion

This project successfully demonstrates a **complete WebAssembly execution environment** with a native Windows host, controlled interaction, and runtime-replaceable application logic, fulfilling all stated project requirements.

