#include <stdio.h>
#include <stdlib.h>

#include "../wasm3/source/wasm3.h"
#include "../wasm3/source/m3_env.h"
#include "../wasm3/source/m3_api_wasi.h"


/* ================================
   Host function callable from WASM
   Signature: void host_print(i32)
   ================================ */
m3ApiRawFunction(host_print)
{
    m3ApiGetArg(int32_t, value);
    printf("[host_print] value = %d\n", value);
    m3ApiSuccess();
}


/* ================================
   Helper to load and execute a WASM module
   ================================ */
void run_wasm(const char* path)
{
    IM3Environment env = m3_NewEnvironment();
    IM3Runtime runtime = m3_NewRuntime(env, 1024, NULL);
    IM3Module module = NULL;
    IM3Function f_run = NULL;
    M3Result result = m3Err_none;

    printf("\nLoading WASM module: %s\n", path);

    /* ---- Load file ---- */
    FILE* f = fopen(path, "rb");
    if (!f) {
        printf("Cannot open WASM file\n");
        return;
    }

    fseek(f, 0, SEEK_END);
    long fsize = ftell(f);
    fseek(f, 0, SEEK_SET);

    uint8_t* wasm = (uint8_t*)malloc(fsize);
    fread(wasm, 1, fsize, f);
    fclose(f);

    /* ---- Parse module ---- */
    result = m3_ParseModule(env, &module, wasm, fsize);
    if (result) {
        printf("ParseModule: %s\n", result);
        free(wasm);
        return;
    }
    /* ---- Create runtime ---- */
    IM3Runtime runtime = m3_NewRuntime(env, 1024, NULL);
    if (!runtime) {
        printf("Failed to create runtime\n");
        free(wasm);
        return;
    }
    /* ---- Load module ---- */
    result = m3_LoadModule(runtime, module);
    if (result) {
        printf("LoadModule: %s\n", result);
        free(wasm);
        return;
    }
      result = m3_LinkRawFunction(module, "env", "host_print", "v(i)", &host_print);
    if (result) {
        printf("LinkRawFunction: %s\n", result);
        free(wasm);
        m3_FreeRuntime(runtime);
        return;
    }

   

    /* ---- Find exported WASM function ---- */
    result = m3_FindFunction(&f_run, runtime, "run");
    if (result) {
        printf("FindFunction: %s\n", result);
        free(wasm);
        return;
    }

    /* ---- Call WASM ---- */
    result = m3_CallV(f_run);
    if (result) {
        printf("CallV: %s\n", result);
        free(wasm);
        return;
    }

    printf("WASM module executed successfully!\n");

    /* ---- Cleanup ---- */
    free(wasm);
    m3_FreeRuntime(runtime);
    m3_FreeEnvironment(env);
}


/* ================================
   Entry point
   ================================ */
int main(void)
{
    printf("Host application running on Windows with Wasm3\n");

    /* Run first module */
run_wasm("modules\\module1.wasm");

    /* Swap module at runtime */
run_wasm("modules\\module2.wasm");

    return 0;
}
