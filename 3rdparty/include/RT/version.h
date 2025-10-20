#ifndef RT_LIBVERSION
#define RT_LIBVERSION

//  Registration Toolkit
//
//  Copyright ATHENS UNIVERSITY OF ECONOMICS AND BUSINESS GRAPHICS GROUP 2016
//  Author: GEORGIOS PAPAIOANNOU (gepap@aueb.gr)

/*! \file version.h provides toolkit version and corresponding query functionality.
*/

/*! \def RT_MAJOR_VERSION
\brief the major version number of the Registration Toolkit.

\sa rtGetVersionString(), rtGetMajorVersion(), rtGetMinorVersion()
*/
#define RT_MAJOR_VERSION 1

/*! \def RT_MINOR_VERSION
\brief the minor version number of the Registration Toolkit.

\sa rtGetVersionString(), rtGetMajorVersion(), rtGetMinorVersion()
*/
#define RT_MINOR_VERSION 0

#include <string>

/*! \namespace rt This is the global namespace for all Registration Toolkit funcions and classes.
*/
namespace rt
{
	/*! \fn rtGetVersionString 
	* \brief Returns the major and minor version of the toolkit in the form "major.minor"
	*/
	std::string rtGetVersionString() { return std::to_string(int(RT_MAJOR_VERSION)) + "." + std::to_string(int(RT_MINOR_VERSION)); }

	/*! \fn rtGetMajorVersion 
	* \brief Returns the major version of the toolkit
	*/
	int rtGetMajorVersion() { return RT_MAJOR_VERSION; }
	
	/*! \fn rtGetMinorVersion 
	\brief Returns the minor version of the toolkit
	*/
	int rtGetMinorVersion() { return RT_MINOR_VERSION; }
}

#endif