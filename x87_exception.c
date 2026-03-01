/*
 * x87 exception handling demo
 *
 * Copyright (c) 2026 Akihiro Sagawa
 *
 * This software is released under the MIT license, see LICENSE.
 *
 */
#include <float.h>
#include <stdio.h>
#include <tchar.h>
#include <locale.h>
#include <windows.h>
#ifdef _MSC_VER
#pragma fenv_access(on)
#endif

static int counter;

static LONG WINAPI exception_handler(EXCEPTION_POINTERS* exp)
{
    CONTEXT* ctx = exp->ContextRecord;
    DWORD code = exp->ExceptionRecord->ExceptionCode;
    printf("Exception code: %#x\n", code);

    if (++counter > 5)
    {
        printf("Too many exceptions, exiting...\n");
        exit(0);
    }

    switch (code)
    {
    case EXCEPTION_FLT_DIVIDE_BY_ZERO:
    case EXCEPTION_FLT_INEXACT_RESULT:
    case EXCEPTION_FLT_INVALID_OPERATION:
    case EXCEPTION_FLT_OVERFLOW:
    case EXCEPTION_FLT_STACK_CHECK:
    case EXCEPTION_FLT_UNDERFLOW:
    {
        printf("    EIP=%p, FSW=%04lx\n",
                ctx->Eip, ctx->FloatSave.StatusWord);
        /* test x87 Exception Summary Status bit */
        if (ctx->FloatSave.StatusWord & 0x80)
        {
            ctx->FloatSave.StatusWord &= ~0xbf;
            return EXCEPTION_CONTINUE_EXECUTION;
        }
        /* non x87-error */
        break;
    }
    }

    return EXCEPTION_CONTINUE_SEARCH;
}

static void divide(int argc, LPTSTR argv[])
{
    static double a, b, z = 0;
    a = argc % 2;
    b = a / z;

    printf("%f\n", b);
}

int _tmain(int argc, LPTSTR argv[])
{
    static void* ExceptionHandler;

    _tsetlocale(LC_ALL, _T(""));
    _control87(0, _MCW_EM);

    ExceptionHandler = AddVectoredExceptionHandler(TRUE, exception_handler);
    divide(argc, argv);
    if (ExceptionHandler)
        RemoveVectoredExceptionHandler(ExceptionHandler);

    return 0;
}
