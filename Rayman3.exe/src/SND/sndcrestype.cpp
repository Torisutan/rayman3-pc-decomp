#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CResType::CResType(const char *cz_ResDataClassName, const char *cz_Name)
    : m_b2D(false), m_b3D(false), m_bPlayable(false), m_oInterface(cz_Name), m_czResDataClassName(cz_ResDataClassName)
{
}
