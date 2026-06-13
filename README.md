# Classic UAC — Token Privilege Escalation (PoC)

A minimal Windows proof-of-concept demonstrating process token duplication and privilege adjustment via the Win32 API to spawn an elevated process without a UAC prompt.

> **Disclaimer:** This project is for **educational and research purposes only**.  
> Only run this on systems you own or have explicit written permission to test.  
> Misuse may violate local laws and/or Microsoft's terms of service.

---

## How It Works

1. **Spawn a hidden `cmd.exe`** via `CreateProcessW` with `CREATE_NO_WINDOW`.
2. **Open the process token** with rights to query, duplicate, and adjust privileges.
3. **Enable `SeDebugPrivilege`** using `LookupPrivilegeValueW` + `AdjustTokenPrivileges`.
4. **Duplicate the token** with `DuplicateTokenEx` as a primary token.
5. **Spawn an elevated process** using `CreateProcessWithTokenW` with the duplicated token.

All handles are managed via a lightweight RAII `HandleGuard` wrapper to prevent leaks on any code path.

---

## Requirements

| Requirement | Detail |
|---|---|
| OS | Windows 10 / 11 |
| Compiler | MSVC (Visual Studio) or MinGW-w64 |
| Privileges | Must be run as **Administrator** (the token being duplicated needs sufficient rights) |
| Headers | `Windows.h` (Win32 SDK) |

---

## Build

### Visual Studio (MSVC)

```bash
cl /EHsc /W4 UAC.cpp /link advapi32.lib
```

### MinGW-w64

```bash
g++ -o UAC.exe UAC.cpp -ladvapi32
```

---

## Usage

```
UAC.exe
```

On success, a new elevated `cmd.exe` process is spawned silently.  
On failure, an error message with the Win32 error code is printed to `stderr`.

---

## Key API Reference

| Function | Purpose |
|---|---|
| `CreateProcessW` | Spawn the initial hidden process |
| `OpenProcessToken` | Obtain a handle to the process's access token |
| `LookupPrivilegeValueW` | Resolve the LUID for `SeDebugPrivilege` |
| `AdjustTokenPrivileges` | Enable the privilege in the token |
| `DuplicateTokenEx` | Create a primary token copy |
| `CreateProcessWithTokenW` | Launch a new process under the duplicated token |

---

## Project Structure

```
Classic UAC/
├── UAC.cpp       # Main source file
└── README.md     # This file
```

---

## References

- [Microsoft Docs — Token Privileges](https://learn.microsoft.com/en-us/windows/win32/secauthz/privileges)
- [Microsoft Docs — CreateProcessWithTokenW](https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-createprocesswithtokenw)
- [Microsoft Docs — AdjustTokenPrivileges](https://learn.microsoft.com/en-us/windows/win32/api/securitybaseapi/nf-securitybaseapi-adjusttokenprivileges)
