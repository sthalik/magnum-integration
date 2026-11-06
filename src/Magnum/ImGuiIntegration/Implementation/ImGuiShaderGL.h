#ifndef Magnum_ImGuiIntegration_Implementation_ImGuiShaderGL_h
#define Magnum_ImGuiIntegration_Implementation_ImGuiShaderGL_h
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

#include <Magnum/GL/AbstractShaderProgram.h>
#include <Magnum/GL/Attribute.h>
#include <Magnum/Math/Color.h>

#include "Magnum/ImGuiIntegration/visibility.h"

namespace Magnum { namespace ImGuiIntegration { namespace Implementation {

/* Draws ImGui's vertices the way Shaders::FlatGL2D with Flag::Textured and
   Flag::VertexColor does, without linking Shaders and its GLSL resources */
class MAGNUM_IMGUIINTEGRATION_EXPORT ImGuiShaderGL: public GL::AbstractShaderProgram {
    public:
        typedef GL::Attribute<0, Vector2> Position;
        typedef GL::Attribute<1, Vector2> TextureCoordinates;
        typedef GL::Attribute<2, Magnum::Color4> Color4;

        explicit ImGuiShaderGL();
        explicit ImGuiShaderGL(NoCreateT) noexcept: GL::AbstractShaderProgram{NoCreate} {}

        ImGuiShaderGL(const ImGuiShaderGL&) = delete;
        ImGuiShaderGL(ImGuiShaderGL&&) noexcept = default;
        ImGuiShaderGL& operator=(const ImGuiShaderGL&) = delete;
        ImGuiShaderGL& operator=(ImGuiShaderGL&&) noexcept = default;

        ImGuiShaderGL& setTransformationProjectionMatrix(const Matrix3& matrix);
        ImGuiShaderGL& bindTexture(GL::Texture2D& texture);

    private:
        Int _transformationProjectionMatrixUniform{};
};

}}}

#endif
