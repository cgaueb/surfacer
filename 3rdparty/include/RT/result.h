#ifndef RT_RESULT
#define RT_RESULT

//  Registration Toolkit
//
//  Copyright ATHENS UNIVERSITY OF ECONOMICS AND BUSINESS GRAPHICS GROUP 2016
//  Author: GEORGIOS PAPAIOANNOU (gepap@aueb.gr)

#include <string>

namespace rt
{
	/*! \brief rtResult is a helper class to accommodate the result code of an operation along with an (optional) result message.
	*
	*  Most non-trivial operations in the Registration Toolkit return a new instance of this class to signify either the 
	*  successful termination of the operation or the error code and corresponding explanation of the error. The error code
	*  is contained in the code public member variable and the corresponding explanation for the returned result in the 
	*  message member variable.
	*/
	class rtResult
	{
	public:
		/*! The result code enumeration type.
		*
		* The return code type provides a brief description of the nature of the result of an operation. More details are
		* given in the message member variable of the rtResult class.
		*/
		enum rt_result_code_t 
		{
			RT_OK=0,				//!< Operation terminated normally. No errors.
			RT_INVALID_PARAMS,		//!< One or more of the parameter values was invalid.
			RT_INVALID_OPERATION,	//!< The call to a function could not be completed since dpendent data were not properly initialized.
			RT_INTERNAL_ERROR,		//!< Operation was terminated due to an unexpected (internal) error. 
			RT_CANCELLED,			//!< Operation was cancelled by the calling function.
			RT_FAILURE,				//!< Operation failed to produce a valid result
			RT_END_OF_DATA			//!< Operation terminated due to lack of sufficient data. 
		};

		rt_result_code_t code = RT_OK; //!< The return code. Default value is RT_OK.
		std::string message;           //!< The return code detailed message. By default it is empty.

		/*! The default constructor. Return code is set to RT_OK and the message is empty.
		*/
		rtResult() {};

		/*! Full parameter initialization constructor.
		*
		* \param c is the return code value.
		* \param m is the (optional) message to include in the result instance (default value is an empty string)
		*/
		rtResult(rt_result_code_t c, const std::string m = "") { message = m; code = c; }

		operator bool() const
		{
			return code == RT_OK;
		}

	};
}


#endif