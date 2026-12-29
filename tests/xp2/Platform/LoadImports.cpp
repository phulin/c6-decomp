extern "C" __declspec(dllimport) bool CheckGameImports();

int main() {
    return CheckGameImports() ? 0 : 1;
}
