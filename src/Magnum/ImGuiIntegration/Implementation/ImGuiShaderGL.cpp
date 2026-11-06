/*
    This file is part of Magnum.

    Copyright © 2010, 2011, 2012, 2013, 2014, 2015, 2016, 2017, 2018, 2019,
                2020, 2021, 2022, 2023, 2024, 2025, 2026
              Vladimír Vondruš <mosra@centrum.cz>

    Permission is hereby granted, free of charge, to any person obtaining a
    copy of this software and associated documentation files (the "Software"),
    to deal in the Software without restriction, including without limitation
    the rights to use, copy, modify, merge, publish, distribute, sublicense,
    and/or sell copies of the Software, and to permit persons to whom the
    Software is furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included
    in all copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
    THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
    FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
    DEALINGS IN THE SOFTWARE.
*/

#include "ImGuiShaderGL.h"

#include <Corrade/Containers/Iterable.h>
#include <Corrade/Containers/StringView.h>
#include <Magnum/GL/Context.h>
#include <Magnum/GL/Shader.h>
#include <Magnum/GL/Texture.h>
#include <Magnum/GL/Version.h>
#include <Magnum/Math/Matrix3.h>

namespace Magnum { namespace ImGuiIntegration { namespace Implementation {

using namespace Containers::Literals;

namespace {

enum: Int { TextureUnit = 0 };

constexpr Containers::StringView VertexSource =
#ifdef MAGNUM_IMGUIINTEGRATION_GL330_ONLY
R"(
layout(location = 0) in highp vec2 position;
layout(location = 1) in mediump vec2 textureCoordinates;
layout(location = 2) in lowp vec4 vertexColor;
)"
#else
R"(
#if (!defined(GL_ES) && __VERSION__ >= 130) || (defined(GL_ES) && __VERSION__ >= 300)
#define NEW_GLSL
#endif
#if !defined(GL_ES) && __VERSION__ < 130
#define highp
#define mediump
#define lowp
#endif
#ifndef NEW_GLSL
#define in attribute
#define out varying
#endif

in highp vec2 position;
in mediump vec2 textureCoordinates;
in lowp vec4 vertexColor;
)"
#endif
R"(
uniform highp mat3 transformationProjectionMatrix;

out mediump vec2 interpolatedTextureCoordinates;
out lowp vec4 interpolatedVertexColor;

void main() {
    gl_Position.xywz = vec4(transformationProjectionMatrix*vec3(position, 1.0), 0.0);
    interpolatedTextureCoordinates = textureCoordinates;
    interpolatedVertexColor = vertexColor;
}
)"_s;

constexpr Containers::StringView FragmentSource =
#ifdef MAGNUM_IMGUIINTEGRATION_GL330_ONLY
R"(
out lowp vec4 fragmentColor;
)"
#else
R"(
#if (!defined(GL_ES) && __VERSION__ >= 130) || (defined(GL_ES) && __VERSION__ >= 300)
#define NEW_GLSL
#endif
#if !defined(GL_ES) && __VERSION__ < 130
#define highp
#define mediump
#define lowp
#endif
#ifndef NEW_GLSL
#define in varying
#define texture texture2D
#define fragmentColor gl_FragColor
#else
out lowp vec4 fragmentColor;
#endif
)"
#endif
R"(
uniform lowp sampler2D textureData;

in mediump vec2 interpolatedTextureCoordinates;
in lowp vec4 interpolatedVertexColor;

void main() {
    fragmentColor = texture(textureData, interpolatedTextureCoordinates)*interpolatedVertexColor;
}
)"_s;

}

ImGuiShaderGL::ImGuiShaderGL() {
    #ifdef MAGNUM_IMGUIINTEGRATION_GL330_ONLY
    #ifndef MAGNUM_TARGET_GLES
    constexpr GL::Version version = GL::Version::GL330;
    #else
    constexpr GL::Version version = GL::Version::GLES300;
    #endif
    #elif !defined(MAGNUM_TARGET_GLES)
    const GL::Version version = GL::Context::current().supportedVersion({GL::Version::GL320, GL::Version::GL310, GL::Version::GL300, GL::Version::GL210});
    #else
    const GL::Version version = GL::Context::current().supportedVersion({GL::Version::GLES300, GL::Version::GLES200});
    #endif

    GL::Shader vert{version, GL::Shader::Type::Vertex};
    vert.addSource(VertexSource)
        .submitCompile();

    GL::Shader frag{version, GL::Shader::Type::Fragment};
    frag.addSource(FragmentSource)
        .submitCompile();

    attachShaders({vert, frag});
    #ifndef MAGNUM_IMGUIINTEGRATION_GL330_ONLY
    bindAttributeLocation(Position::Location, "position"_s);
    bindAttributeLocation(TextureCoordinates::Location, "textureCoordinates"_s);
    bindAttributeLocation(Color4::Location, "vertexColor"_s);
    #endif
    submitLink();
    CORRADE_INTERNAL_ASSERT_OUTPUT(checkLink({vert, frag}));

    _transformationProjectionMatrixUniform = uniformLocation("transformationProjectionMatrix"_s);
    setUniform(uniformLocation("textureData"_s), TextureUnit);
}

ImGuiShaderGL& ImGuiShaderGL::setTransformationProjectionMatrix(const Matrix3& matrix) {
    setUniform(_transformationProjectionMatrixUniform, matrix);
    return *this;
}

ImGuiShaderGL& ImGuiShaderGL::bindTexture(GL::Texture2D& texture) {
    texture.bind(TextureUnit);
    return *this;
}

}}}
