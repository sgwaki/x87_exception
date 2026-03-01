# What's this?
This code demonstrates x87 exception handling with Vectorized Exception Handler (VEH).

# Symptom
Even after returning `EXCEPTION_CONTINUE_EXECUTION` in VEH handler, floating-point exceptions continue to occur at the same address on Windows 11. This doesn't happen on Windows 10.

## Windows 11 (25H2)
```
> x87_exception.exe
Exception code: 0xc000008e
    EIP=009415f9, FSW=b084
Exception code: 0xc000008e
    EIP=009415f9, FSW=b084
Exception code: 0xc000008e
    EIP=009415f9, FSW=b084
Exception code: 0xc000008e
    EIP=009415f9, FSW=b084
Exception code: 0xc000008e
    EIP=009415f9, FSW=b084
Exception code: 0xc000008e
Too many exceptions, exiting...
```

## Windows 10 (22H2)
```
> x87_exception.exe
Exception code: 0xc000008e
    EIP=001415f9, FSW=b084
0.000000
```

# How to compile
## Visual Studio 2022
Run the following command inside `x86 Native Tools Command Prompt for VS 2022`.
```batchfile
cl /arch:IA32 x87_exception.c
```
## Ubuntu 24.04
After installing `gcc-mingw-w64-i686-win32` package, just run `make`.
```shell
make
```

# Frequently asked questions
## Why can't we use Structured Exception Handling (SEH)?
MinGW-w64-gcc does not support SEH on 32-bit Windows.

## Why can't we skip the instruction that triggers the exception?
x87 exceptions are *delayed*. That means the exception is not raised at the instruction that causes it, but at a subsequent instruction. Because of this delayed behavior, the instruction that would trigger the exception cannot simply be skipped.

# License
The source code released under MIT License, see LICENSE.
