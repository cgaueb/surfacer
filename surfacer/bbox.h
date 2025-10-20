#pragma once

#include "glm/glm.hpp"

class BBox
{
protected:
    glm::vec3 m_size;
    glm::vec3 m_min;
    glm::vec3 m_max;
    glm::vec3 m_center;

public:
    BBox() { makeEmpty(); }
    BBox(glm::vec3 corner_min, glm::vec3 corner_max) { set(corner_min, corner_max); }

    void makeEmpty();

    void set(glm::vec3 corner_min, glm::vec3 corner_max);
    
    void setSymmetrical(glm::vec3 center_point, glm::vec3 sz);
    
    inline glm::vec3 getSize(void) const { return m_size; }
    
    float  getMaxSide(void);

    inline glm::vec3 getCenter(void) const { return m_center; }
    
    inline glm::vec3 getMin(void) const { return m_min; }
    
    inline glm::vec3 getMax(void) const { return m_max; }

    inline bool isValid(void) const
    {
        return m_max[0] >= m_min[0] && m_max[1] >= m_min[1] && m_max[2] >= m_min[2];
    }
    
    inline float getRadius(void) const { return sqrt(getRadius2()); }

    inline float getRadius2() const { return 0.25f * (glm::dot(m_size,m_size)); }

    // Returns a specific corner of the bounding box.
    // pos specifies the corner as a number between 0 and 7.
    // Each bit selects an axis, X, Y, or Z from least- to
    // most-significant. Unset bits select the m_minimum value
    // for that axis, and set bits select the m_maximum.
    const glm::vec3 getCorner(unsigned int pos) const;
    
    // Expands the bounding box to include the given coordinate.
    // If the box is uninitialized, set its m_min and m_max extents to v. */
    void expandBy(const glm::vec3& v);

    // Expands this bounding box to include the given bounding box.
    // If this box is uninitialized, set it equal to box.
    void expandBy(const BBox& bbox);

    // Returns true if this bounding box contains the specified coordinate.
    bool contains(const glm::vec3& v) const
    {
        return isValid() &&
            (v[0] >= m_min[0] && v[0] <= m_max[0]) &&
            (v[1] >= m_min[1] && v[1] <= m_max[1]) &&
            (v[2] >= m_min[2] && v[2] <= m_max[2]);
    }

    glm::vec3 closestPoint(const glm::vec3 & p)
    {
        if (contains(p))
            return p;

        glm::vec3 p_l = p - m_center;

        glm::vec3   d = glm::abs(p) - m_size/2.0f;
        float  m = glm::min(0.0f, glm::max(d.x, glm::max(d.y, d.z)));
        return p_l - glm::vec3(d.x >= m ? d.x : 0.0f, d.y >= m ? d.y : 0.0f, d.z >= m ? d.z : 0.0f) * glm::sign(p) + m_center;
    }

    

};