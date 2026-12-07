//
//  GLFWMetalLayer-apple.h
//  MulleGLFW
//
//  Copyright (c) 2026 Nat! - Mulle kybernetiK.
//  All rights reserved.
//
//
//  Redistribution and use in source and binary forms, with or without
//  modification, are permitted provided that the following conditions are met:
//
//  Redistributions of source code must retain the above copyright notice, this
//  list of conditions and the following disclaimer.
//
//  Redistributions in binary form must reproduce the above copyright notice,
//  this list of conditions and the following disclaimer in the documentation
//  and/or other materials provided with the distribution.
//
//  Neither the name of Mulle kybernetiK nor the names of its contributors
//  may be used to endorse or promote products derived from this software
//  without specific prior written permission.
//
//  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
//  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
//  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
//  ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
//  LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
//  CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
//  SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
//  INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
//  CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
//  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
//  POSSIBILITY OF SUCH DAMAGE.
//

//
//  GLFWMetalLayer-apple.h
//  MulleGLFW
//
//  Pure C interface to the Apple-runtime Metal layer shim
//  (GLFWMetalLayer-apple.m). Safe to include from mulle-objc translation
//  units: it declares only C functions operating on opaque void * handles and
//  references no Objective-C types.
//
#ifndef mulle_glfw_metal_layer_apple_h__
#define mulle_glfw_metal_layer_apple_h__

#ifdef __APPLE__

#if defined( __cplusplus)
extern "C" {
#endif

// Create + attach a CAMetalLayer to the cocoa window (glfwGetCocoaWindow
// result, passed as void *). Returns an opaque CAMetalLayer * (retained) or
// NULL. Release with MulleGLFWMetalLayerRelease.
MULLE_GLFW_GLOBAL
void   *MulleGLFWMetalLayerCreate( void *nsWindowPointer);

// Sync the layer's drawableSize to the framebuffer pixel size on resize.
MULLE_GLFW_GLOBAL
void    MulleGLFWMetalLayerSetDrawableSize( void *layer, double width, double height);

// Acquire the layer's next drawable, clear it to the given RGBA color via a
// render pass, and present it. Pure C boundary; all Metal ObjC messaging is
// contained in the shim. Intended as a minimal on-screen present for tests and
// as a reference present path.
MULLE_GLFW_GLOBAL
void    MulleGLFWMetalLayerPresentClear( void *layer,
                                         double r, double g, double b, double a);

// Borrowed id<MTLDevice> as void * (not retained), or NULL.
MULLE_GLFW_GLOBAL
void   *MulleGLFWMetalLayerDevice( void *layer);

// Release the reference from MulleGLFWMetalLayerCreate.
MULLE_GLFW_GLOBAL
void    MulleGLFWMetalLayerRelease( void *layer);

#if defined( __cplusplus)
}
#endif

#endif // __APPLE__

#endif // mulle_glfw_metal_layer_apple_h__
