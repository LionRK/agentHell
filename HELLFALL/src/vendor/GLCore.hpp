// ============================================================================
// HELLFALL :: vendor/GLCore.hpp
// Single include point for OpenGL 4.5 Core + loader glue.
// On Windows a real loader (glad) can be dropped in; here we use the vendor
// libGL/libOpenGL dispatch table which fully implements 4.5 entry points.
// All extension-loaded calls additionally go through SDL_GL_GetProcAddress.
// ============================================================================
#pragma once

#define GL_GLEXT_PROTOTYPES 1
#include <GL/gl.h>
#include <GL/glext.h>

#include <SDL3/SDL.h>
#include <cstddef>

namespace hf {

// Resolve an OpenGL function pointer robustly (vendor lib + SDL loader).
inline void* glResolve(const char* name) {
    void* p = reinterpret_cast<void*>(SDL_GL_GetProcAddress(name));
    return p;
}

template <typename FuncPtr>
inline FuncPtr glLoad(const char* name, FuncPtr fallback) {
    void* p = glResolve(name);
    return p ? reinterpret_cast<FuncPtr>(p) : fallback;
}

// Load the handful of functions whose prototypes may not be exported directly
// by every vendor stub on Linux; everything else uses the libGL prototypes.
struct GLLoader {
    PFNGLCREATESHADERPROC              CreateShader = nullptr;
    PFNGLSHADERSOURCEPROC              ShaderSource = nullptr;
    PFNGLCOMPILESHADERPROC             CompileShader = nullptr;
    PFNGLATTACHSHADERPROC              AttachShader = nullptr;
    PFNGLLINKPROGRAMPROC               LinkProgram = nullptr;
    PFNGLUSEPROGRAMPROC                UseProgram = nullptr;
    PFNGLGETUNIFORMLOCATIONPROC        GetUniformLocation = nullptr;
    PFNGLGENVERTEXARRAYSPROC           GenVertexArrays = nullptr;
    PFNGLBINDVERTEXARRAYPROC           BindVertexArray = nullptr;
    PFNGLGENBUFFERSPROC                GenBuffers = nullptr;
    PFNGLBINDBUFFERPROC                BindBuffer = nullptr;
    PFNGLBUFFERDATAPROC                BufferData = nullptr;
    PFNGLDELETESHADERPROC              DeleteShader = nullptr;
    PFNGLENABLEVERTEXATTRIBARRAYPROC   EnableVertexAttribArray = nullptr;
    PFNGLVERTEXATTRIBPOINTERPROC       VertexAttribPointer = nullptr;
    PFNGLACTIVETEXTUREPROC             ActiveTexture = nullptr;
    PFNGLBINDTEXTUREPROC               BindTexture = nullptr;
    PFNGLGENTEXTURESPROC               GenTextures = nullptr;
    PFNGLDELETETEXTURESPROC            DeleteTextures = nullptr;
    PFNGLTEXIMAGE2DPROC                TexImage2D = nullptr;
    PFNGLTEXPARAMETERIPROC             TexParameteri = nullptr;
    PFNGLGENERATEMIPMAPPROC            GenerateMipmap = nullptr;
    PFNGLDRAWARRAYSINSTANCEDPROC       DrawArraysInstanced = nullptr;
    PFNGLDRAWELEMENTSINSTANCEDPROC     DrawElementsInstanced = nullptr;
    PFNGLVERTEXATTRIBDIVISORPROC       VertexAttribDivisor = nullptr;
    PFNGLFRAMEBUFFERTEXTURE2DPROC      FramebufferTexture2D = nullptr;
    PFNGLRENDERBUFFERSTORAGEPROC       RenderbufferStorage = nullptr;
    PFNGLBLITFRAMEBUFFERPROC           BlitFramebuffer = nullptr;

    bool Load() {
        CreateShader            = (PFNGLCREATESHADERPROC)glLoad("glCreateShader", &glCreateShader);
        ShaderSource            = (PFNGLSHADERSOURCEPROC)glLoad("glShaderSource", &glShaderSource);
        CompileShader           = (PFNGLCOMPILESHADERPROC)glLoad("glCompileShader", &glCompileShader);
        AttachShader            = (PFNGLATTACHSHADERPROC)glLoad("glAttachShader", &glAttachShader);
        LinkProgram             = (PFNGLLINKPROGRAMPROC)glLoad("glLinkProgram", &glLinkProgram);
        UseProgram              = (PFNGLUSEPROGRAMPROC)glLoad("glUseProgram", &glUseProgram);
        GetUniformLocation      = (PFNGLGETUNIFORMLOCATIONPROC)glLoad("glGetUniformLocation", &glGetUniformLocation);
        GenVertexArrays         = (PFNGLGENVERTEXARRAYSPROC)glLoad("glGenVertexArrays", &glGenVertexArrays);
        BindVertexArray         = (PFNGLBINDVERTEXARRAYPROC)glLoad("glBindVertexArray", &glBindVertexArray);
        GenBuffers              = (PFNGLGENBUFFERSPROC)glLoad("glGenBuffers", &glGenBuffers);
        BindBuffer              = (PFNGLBINDBUFFERPROC)glLoad("glBindBuffer", &glBindBuffer);
        BufferData              = (PFNGLBUFFERDATAPROC)glLoad("glBufferData", &glBufferData);
        DeleteShader            = (PFNGLDELETESHADERPROC)glLoad("glDeleteShader", &glDeleteShader);
        EnableVertexAttribArray = (PFNGLENABLEVERTEXATTRIBARRAYPROC)glLoad("glEnableVertexAttribArray", &glEnableVertexAttribArray);
        VertexAttribPointer     = (PFNGLVERTEXATTRIBPOINTERPROC)glLoad("glVertexAttribPointer", &glVertexAttribPointer);
        ActiveTexture           = (PFNGLACTIVETEXTUREPROC)glLoad("glActiveTexture", &glActiveTexture);
        BindTexture             = (PFNGLBINDTEXTUREPROC)glLoad("glBindTexture", &glBindTexture);
        GenTextures             = (PFNGLGENTEXTURESPROC)glLoad("glGenTextures", &glGenTextures);
        DeleteTextures          = (PFNGLDELETETEXTURESPROC)glLoad("glDeleteTextures", &glDeleteTextures);
        TexImage2D              = (PFNGLTEXIMAGE2DPROC)glLoad("glTexImage2D", &glTexImage2D);
        TexParameteri           = (PFNGLTEXPARAMETERIPROC)glLoad("glTexParameteri", &glTexParameteri);
        GenerateMipmap          = (PFNGLGENERATEMIPMAPPROC)glLoad("glGenerateMipmap", &glGenerateMipmap);
        DrawArraysInstanced     = (PFNGLDRAWARRAYSINSTANCEDPROC)glLoad("glDrawArraysInstanced", &glDrawArraysInstanced);
        DrawElementsInstanced   = (PFNGLDRAWELEMENTSINSTANCEDPROC)glLoad("glDrawElementsInstanced", &glDrawElementsInstanced);
        VertexAttribDivisor     = (PFNGLVERTEXATTRIBDIVISORPROC)glLoad("glVertexAttribDivisor", &glVertexAttribDivisor);
        FramebufferTexture2D    = (PFNGLFRAMEBUFFERTEXTURE2DPROC)glLoad("glFramebufferTexture2D", &glFramebufferTexture2D);
        RenderbufferStorage     = (PFNGLRENDERBUFFERSTORAGEPROC)glLoad("glRenderbufferStorage", &glRenderbufferStorage);
        BlitFramebuffer         = (PFNGLBLITFRAMEBUFFERPROC)glLoad("glBlitFramebuffer", &glBlitFramebuffer);
        return CreateShader && LinkProgram && DrawArraysInstanced;
    }
};

inline GLLoader& GL() {
    static GLLoader loader;
    return loader;
}

} // namespace hf
