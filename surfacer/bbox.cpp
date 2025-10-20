#include "bbox.h"

void BBox::makeEmpty()
{
    m_min = glm::vec3(FLT_MAX, FLT_MAX, FLT_MAX);
    m_max = glm::vec3(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    m_center = m_size = glm::vec3(0.0f, 0.0f, 0.0f);
}

void BBox::set(glm::vec3 corner_m_min, glm::vec3 corner_m_max)
{
    m_min = corner_m_min; m_max = corner_m_max;
    m_size = m_max - m_min; m_center = (m_min + m_max) / float(2.0f);
}

void BBox::setSymmetrical(glm::vec3 center_point, glm::vec3 sz)
{
    m_size = sz; m_center = center_point;
    m_min = m_center - m_size / 2.0f;
    m_max = m_center + m_size / 2.0f;
}

float BBox::getMaxSide(void)
{
   float maxside;

    if (m_size[0] > m_size[1])
    {
        if (m_size[0] > m_size[2])
            maxside = m_size[0];
        else
            maxside = m_size[2];
    }
    else
    {
        if (m_size[1] > m_size[2])
            maxside = m_size[1];
        else
            maxside = m_size[2];
    }

    return maxside;
}

const glm::vec3 BBox::getCorner(unsigned int pos) const
{
    glm::vec3 v = m_min;
    if (1 & pos) v.x += m_size.x;
    if (2 & pos) v.y += m_size.y;
    if (4 & pos) v.z += m_size.z;
    return v;
}

void BBox::expandBy(const glm::vec3& v)
{
    if (v[0] < m_min[0]) m_min[0] = v[0];
    if (v[0] > m_max[0]) m_max[0] = v[0];
                         
    if (v[1] < m_min[1]) m_min[1] = v[1];
    if (v[1] > m_max[1]) m_max[1] = v[1];
                         
    if (v[2] < m_min[2]) m_min[2] = v[2];
    if (v[2] > m_max[2]) m_max[2] = v[2];

    m_size = m_max - m_min; m_center = (m_min + m_max) * 0.5f;
}

void BBox::expandBy(const BBox& bbox)
{
    if (!bbox.isValid()) return;

    if (bbox.getMin()[0] < m_min[0]) m_min[0] = bbox.getMin()[0];
    if (bbox.getMax()[0] > m_max[0]) m_max[0] = bbox.getMax()[0];
                           
    if (bbox.getMin()[1] < m_min[1]) m_min[1] = bbox.getMin()[1];
    if (bbox.getMax()[1] > m_max[1]) m_max[1] = bbox.getMax()[1];
                           
    if (bbox.getMin()[2] < m_min[2]) m_min[2] = bbox.getMin()[2];
    if (bbox.getMax()[2] > m_max[2]) m_max[2] = bbox.getMax()[2];

    m_size = m_max - m_min; m_center = (m_min + m_max) * 0.5f;
}


