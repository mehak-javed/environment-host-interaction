#include <stdio.h>
#include <stdlib.h>
#include "../wasm3/source/wasm3.h"
#include "../wasm3/source/m3_env.h"


// Helper to load and execute a WASM module
void run_wasm(const char* path) {
    IM3Environment env = m3_NewEnvironment();
    IM3Runtime runtime = m3_NewRuntime(env, 1024, NULL);
    IM3Module module;
    IM3Function f_run;
    M3Result result;

    printf("\nLoading WASM module: %s\n", path);

    FILE *f = fopen(path, "rb");
    if (!f) { printf("Cannot open WASM file\n"); return; }
    fseek(f, 0, SEEK_END);
    long fsize = ftell(f);
    fseek(f, 0, SEEK_SET);

    uint8_t *wasm = malloc(fsize);
    fread(wasm, 1, fsize, f);
    fclose(f);

    result = m3_ParseModule(env, &module, wasm, fsize);
    if (result) { printf("ParseModule: %s\n", result); free(wasm); return; }
    result = m3_LoadModule(runtime, module);
    if (result) { printf("LoadModule: %s\n", result); free(wasm); return; }
    result = m3_FindFunction(&f_run, runtime, "run");
    if (result) { printf("FindFunction: %s\n", result); free(wasm); return; }
    result = m3_CallV(f_run);
    if (result) { printf("CallV: %s\n", result); free(wasm); return; }

    printf("WASM module executed successfully!\n");
    free(wasm);

    // Cleanup
    m3_FreeRuntime(runtime);
    m3_FreeEnvironment(env);
}

int main() {
    printf("Host application running on Windows with Wasm3\n");

    // Run first module
    run_wasm("..\\modules\\module1.wasm");

    // Run second module (dynamic replacement)
    run_wasm("..\\modules\\module2.wasm");

    return 0;
}
