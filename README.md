# Holmes

a simple defering library in C. Only in gcc (and kind of in clang) because msvc doesn't allow me to do what
I need and `__builtin_frame_pointer` works differently in gcc and clang.

## usage
See [example_gcc.c](/example_gcc.c) and [example_gcc_clang.c](/example_gcc_clang.c) for full examples.  
As i wanted to keep this library simple, there are only two macros. The defer macro goes
`HOLMES_DEFER(function_pointer, argument)` in your function. `void function(void *argument)`
is the correct declaration for the arguments to the defer macro. The defers are put onto a stack
and called in reverse order of defering (like in go).  
The other macro changes, depending on which compiler you use.
 - **gcc**: add `HOLMES_PRELUDE;` as the first statement in your function. I would have preferred not
    neading this prelude but sadly there is no way around it
 - **gcc** and **clang**: replace your function definition by `HOLMES_WRAP(return_type, name, args)`.
    for example:
    ```c
    static int sum(int a, int b) {
        return a + b;
    }
    ```
    becomes
    ```c
    static HOLMES_WRAP(int, square, (int a, int b)) {
        return a + b;
    }
    ```
## limitations
This part provides an overview of all the limitations, see [technical info](#technical%20info)
for the background on how this library works and use your brain to connect the dots.  
1. **lifetimes**: this library calls the deferred functions after the stack has been cleaned up, so no
   local variables exist at the time of the defer. Obviously the argument is copied, but if you provide
   a pointer to a local variable as an argument it won't work. For those using gcc, the calling of the
   deferred being after function return (kinda), means nested functions won't work either.
2. **limited number of defers**: for simplicity and because of my lazyness, every compilation unit
   (see point 3) can only support 1024 deferring functions with at most 16 defers each.
3. **import into every file**: I've decided to declare everything in the header as static to avoid
   collision and not have a multiple files for such a simple library. However, all implementation and
   globals will be defined in every translation unit you import this header into.
4. **architecture dependant**: This library makes use of inline assembly, which immediately makes this
   whole thing specific to your machine. I've confirmed this works on x86_64 windows with MinGW gcc.
   In theory everything should also work on linux since I don't interact that much with the ABI.
5. **Debugging**: the library fiddles with the return address on the stack, so debuggers probably
   aren't happy and won't show propper backtraces.

## philosophy
I wanted a simple defer system with as little overhead as possible (a single prelude at the start of
a function was my max), that also allows you to not think about wether you are in a defer function
or not. The main, simple approach I would do without a defer library goes something like a `on_return:`
label, with every deferred thing there. I have three issues with this approach. Firstly, the entire
function now needs to be aware that this function defers: all past return statements now need to be
changed to `goto on_return` and every future change to this function must also remember to not `return`.
Next, I don't like how much that approach delocates code and forces you to jump around; the prelude
is already at my limit. With the goto-approach, the programmer has to jump to the return-label when
they want to add a defer. This makes the code unclear because a defer is usually clean-up for a creation.
With defers it's as simple as `allocate var; defer(free, var)`. No splitting up of the code or jumping.
Lastly the goto way has more complicated conditions on the defers; only close if opened for example.

## technical info
The library is conceptually quite simple. The header defines some global variables that keep track of
what every function is deferring and a function that deals with the actual deferring. The `HOLMES_PRELUDE`
macro is the largest part of this library. It exists out of two parts. The first part increments
the counter of which function is deferring, saves the return address of this function and injects
the next part of this macro as the return address on the stack. This is what allows you to freely
use `return` in your function. The second part gets called after the function has technically returned,
does the real parts while trying to save the return value. Basically it puts the registers with the
result in them onto the stack and then calls `holmes_defer_ender` before getting those registers back. 
Finally it goes to the return adress. The macro `HOLMES_DEFER` just adds the function pointer and the
associated argument into the global tables.  
`HOLMES_WRAP` works in exactly the same way, but the assembly is defined in a wrapper function.
