#include "mesh_renderer.hh"

namespace pogl
{
    MeshRenderer::MeshRenderer(const Program& program)
        : program_(program)
    {}

    void MeshRenderer::draw(const Mesh& mesh)
    {
        program_.use();
        vao_.bind();
        vbo_.bind();
        vbo_.set_data(mesh.get_vertices(), DrawUsage::DYNAMIC);
        ebo_.bind();
        ebo_.set_data(mesh.get_indices(), DrawUsage::DYNAMIC);
        vao_.attrib_mesh_pointers();
        glDrawElements(GL_TRIANGLES, mesh.get_indices().size(), GL_UNSIGNED_INT, 0);
    }
} // namespace pogl