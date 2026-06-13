#include <Windows.h>
#include <iostream>
#include <string>
static void ReportError(const std::string& context) {
    std::cerr << "[!] " << context << " failed (error " << GetLastError() << ")\n";
}
struct HandleGuard {
    HANDLE h;
    explicit HandleGuard(HANDLE h = NULL) : h(h) {}
    ~HandleGuard() { if (h && h != INVALID_HANDLE_VALUE) CloseHandle(h); }
    HandleGuard(const HandleGuard&) = delete;
    HandleGuard& operator=(const HandleGuard&) = delete;
    operator HANDLE() const { return h; }
    HANDLE* operator&() { return &h; }
};
int main() {
    STARTUPINFOW si = { sizeof(si) };
    PROCESS_INFORMATION pi = {};
    
    if (!CreateProcessW(L"C:\\Windows\\System32\\cmd.exe", NULL,
        NULL, NULL, FALSE, CREATE_NO_WINDOW,
        NULL, NULL, &si, &pi)) {
        std::cerr << "CreateProcess failed: " << GetLastError() << "\n";
    if (!CreateProcessW(
            L"C:\\Windows\\System32\\cmd.exe", NULL,
            NULL, NULL, FALSE, CREATE_NO_WINDOW,
            NULL, NULL, &si, &pi)) {
        ReportError("CreateProcessW");
        return 1;
    }
    HANDLE hToken = NULL;
    if (!OpenProcessToken(pi.hProcess,
        TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY |
        TOKEN_DUPLICATE | TOKEN_ASSIGN_PRIMARY, &hToken)) {
        std::cerr << "OpenProcessToken failed: " << GetLastError() << "\n";
    HandleGuard hProcess(pi.hProcess);
    HandleGuard hThread(pi.hThread);
    HandleGuard hToken;
    if (!OpenProcessToken(hProcess,
            TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY |
            TOKEN_DUPLICATE | TOKEN_ASSIGN_PRIMARY,
            &hToken)) {
        ReportError("OpenProcessToken");
        return 1;
    }
    TOKEN_PRIVILEGES tp = {};
    tp.PrivilegeCount = 1;
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    if (!LookupPrivilegeValueW(NULL, SE_DEBUG_NAME,
        &tp.Privileges[0].Luid)) {
        std::cerr << "LookupPrivilegeValue failed: " << GetLastError() << "\n";
    if (!LookupPrivilegeValueW(NULL, SE_DEBUG_NAME, &tp.Privileges[0].Luid)) {
        ReportError("LookupPrivilegeValueW");
        return 1;
    }
    if (!AdjustTokenPrivileges(hToken, FALSE, &tp,
        sizeof(TOKEN_PRIVILEGES), NULL, NULL)) {
        std::cerr << "AdjustTokenPrivileges failed: " << GetLastError() << "\n";
    if (!AdjustTokenPrivileges(hToken, FALSE, &tp, sizeof(tp), NULL, NULL) ||
            GetLastError() == ERROR_NOT_ALL_ASSIGNED) {
        ReportError("AdjustTokenPrivileges");
        return 1;
    }
        HANDLE hDupToken = NULL;
    HandleGuard hDupToken;
    if (!DuplicateTokenEx(hToken, TOKEN_ALL_ACCESS, NULL,
        SecurityImpersonation, TokenPrimary, &hDupToken)) {
        std::cerr << "DuplicateTokenEx failed: " << GetLastError() << "\n";
            SecurityImpersonation, TokenPrimary, &hDupToken)) {
        ReportError("DuplicateTokenEx");
        return 1;
    }
    STARTUPINFOW siElevated = { sizeof(siElevated) };
    PROCESS_INFORMATION piElevated = {};
    wchar_t cmdLine[] = L"C:\\Windows\\System32\\cmd.exe";
    if (!CreateProcessWithTokenW(hDupToken, LOGON_WITH_PROFILE,
        NULL, cmdLine, CREATE_NO_WINDOW,
        NULL, NULL, &siElevated, &piElevated)) {
        std::cerr << "CreateProcessWithTokenW failed: " << GetLastError() << "\n";
            NULL, cmdLine, CREATE_NO_WINDOW,
            NULL, NULL, &siElevated, &piElevated)) {
        ReportError("CreateProcessWithTokenW");
        return 1;
    }
    CloseHandle(hDupToken);
    CloseHandle(hToken);
    CloseHandle(pi.hProcess);   CloseHandle(pi.hThread);
    CloseHandle(piElevated.hProcess); CloseHandle(piElevated.hThread);
    CloseHandle(piElevated.hProcess);
    CloseHandle(piElevated.hThread);
    return 0;
}
}  