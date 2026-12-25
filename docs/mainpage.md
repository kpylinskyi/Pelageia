# Pelageia {#mainpage}

Pelageia is an OpenGL 4.6 renderer. That compares CPU-driven rendering and GPU-driven rendering.

## Modules

| Namespace | Headers             | Contents                                                      |
|-----------|---------------------|---------------------------------------------------------------|
| `pel`     | `include/pel/core/` | Log, files, folders, build settings.                          |
| `pel`     | `include/pel/app/`  | The window and the OpenGL context.                            |
| `pel::gl` | `include/pel/gl/`   | Wrappers for OpenGL objects: buffers, shaders, vertex arrays. |

## Rules for the OpenGL wrappers

- One object of a wrapper class owns one OpenGL object.
- You can move a wrapper. You cannot copy a wrapper.
- After a move, `id()` of the old object gives 0.
- The constructor takes a `...Desc` struct. Use designated initializers.
- Each `...Desc` struct has a `debug_name`. RenderDoc and the debug log show this name.
- A constructor throws an exception if the object is not created.

## Make this documentation

Install Doxygen. In the project root, run:

    doxygen

Open `build/docs/html/index.html`.

## Comment rules

The comments use ASD-STE100 Simplified Technical English:

- Write one instruction or one fact in each sentence.
- Write a maximum of 20 words in a procedural sentence and 25 words in a descriptive sentence.
- Use the active voice and the imperative for instructions.
- Use one word for one meaning. For example, "create" for OpenGL objects, not "make" or "allocate".
- Write `@brief` for each public item. Write `@param`, `@return` and `@throws` when they apply.
