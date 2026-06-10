// MobileGlues - gl/dsa.cpp
// Copyright (c) 2025-2026 MobileGL-Dev
// Licensed under the GNU Lesser General Public License v2.1:
//   https://www.gnu.org/licenses/old-licenses/lgpl-2.1.txt
// SPDX-License-Identifier: LGPL-2.1-only
// End of Source File Header

#include "buffer.h"
#include "drawing.h"
#include "log.h"
#include "GL/gl.h"

void glNamedBufferData(GLuint buffer, GLsizeiptr size, const void* data, GLenum usage) {
    LOG()
    LOG_D("glNamedBufferData(%u, %zi, %p, %s)", buffer, size, data, glEnumToString(usage))
    
    // DSA Emulation: Bind -> Data -> Unbind
    GLuint prev_buffer = find_bound_buffer(GL_ARRAY_BUFFER); 
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferData(GL_ARRAY_BUFFER, size, data, usage);
    glBindBuffer(GL_ARRAY_BUFFER, prev_buffer);
    
    CHECK_GL_ERROR
}

void glNamedBufferSubData(GLuint buffer, GLintptr offset, GLsizeiptr size, const void* data) {
    LOG()
    LOG_D("glNamedBufferSubData(%u, %p, %zi, %p)", buffer, offset, size, data)
    
    GLuint prev_buffer = find_bound_buffer(GL_ARRAY_BUFFER);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    GLES.glBufferSubData(GL_ARRAY_BUFFER, offset, size, data);
    glBindBuffer(GL_ARRAY_BUFFER, prev_buffer);
    
    CHECK_GL_ERROR
}

void glNamedBufferStorage(GLuint buffer, GLsizeiptr size, const void* data, GLbitfield flags) {
    LOG()
    LOG_D("glNamedBufferStorage(%u, %zi, %p, %x)", buffer, size, data, flags)
    
    GLuint prev_buffer = find_bound_buffer(GL_ARRAY_BUFFER);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferStorage(GL_ARRAY_BUFFER, size, data, flags);
    glBindBuffer(GL_ARRAY_BUFFER, prev_buffer);
    
    CHECK_GL_ERROR
}

void glNamedBufferParameteriv(GLuint buffer, GLenum pname, GLint* params) {
    LOG()
    LOG_D("glNamedBufferParameteriv(%u, %s, %p)", buffer, glEnumToString(pname), params)
    
    GLuint prev_buffer = find_bound_buffer(GL_ARRAY_BUFFER);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    GLES.glGetBufferParameteriv(GL_ARRAY_BUFFER, pname, params);
    glBindBuffer(GL_ARRAY_BUFFER, prev_buffer);
    
    CHECK_GL_ERROR
}
