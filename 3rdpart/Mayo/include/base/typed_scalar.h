/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include <type_traits>

namespace AudeX {

	template<typename Scalar, typename Tag>
	class TypedScalar {
	public:
		using ScalarType = Scalar;
		static_assert(std::is_scalar<Scalar>::value, "Type T is not scalar");

		TypedScalar() = default;
		explicit TypedScalar(Scalar scalar) : m_scalar(scalar) {}

		Scalar get() const { return m_scalar; }

		bool operator==(const TypedScalar<Scalar, Tag>& other) const {
			return m_scalar == other.m_scalar;
		}

		bool operator!=(const TypedScalar<Scalar, Tag>& other) const {
			return m_scalar != other.m_scalar;
		}

	private:
		Scalar m_scalar;
	};

} // namespace AudeX
