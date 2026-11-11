#pragma once
#include "BlazeEngine/Core/Math/Vector.h"
#include "BlazeEngine/Core/Math/Quaternion.h"

namespace Blaze
{
	template<typename T, uintMem Sx, uintMem Sy>
	struct Matrix
	{
		T arr[Sy][Sx];

		constexpr Matrix()
			: arr({ })
		{
		}						
		constexpr Matrix(const T(&values)[Sy][Sx])
		{
			memcpy(&arr, &values, sizeof(T) * Sx * Sy);
		}		
		constexpr Matrix(const T(&values)[Sx*Sy])
		{
			for (uintMem x = 0; x < Sx; ++x)
				for (uintMem y = 0; y < Sy; ++y)
					arr[x][y] = values[x * Sx + y];
		}
		constexpr Matrix(T* ptr)
		{
			for (uintMem i = 0; i != Sx * Sy; ++i)
				((T*)arr)[i] = ptr[i];
		}

		constexpr void Transpose()
		{
			for (uintMem i = 1; i < Sy; ++i)
				for (uintMem j = 0; j < i; ++j)
					std::swap(this->arr[i][j], this->arr[j][i]);
		}
		constexpr Matrix<T, Sy, Sx> Transposed() const
		{
			Matrix<T, Sy, Sx> mat = *this;			
			for (uintMem i = 0; i < Sy; ++i)
				for (uintMem j = 0; j < Sy; ++j)
					mat.arr[j][i] = arr[i][j];

			return mat;
		}

		template<uintMem Sx2>
		constexpr Matrix<T, Sx2, Sy> operator* (const Matrix<T, Sx2, Sx>& m) const
		{
			Matrix<T, Sx2, Sy> out;
			
			for (uintMem i = 0; i < Sy; ++i)
				for (uintMem k = 0; k < Sx; ++k)				
					for (uintMem j = 0; j < Sx2; ++j)					
						out.arr[i][j] += arr[i][k] * m.arr[k][j];

			return out;
		}
		constexpr Matrix operator* (const T& v) const
		{
			Matrix mat = *this;

			for (uintMem i = 0; i < Sy; ++i)
				for (uintMem j = 0; j < Sx; ++j)
					mat.arr[i][j] *= v;

			return mat;
		}
		constexpr Vector<T, Sy> operator* (const Vector<T, Sy>& v) const
		{
			Vector<T, Sy> out{ };

			for (uintMem i = 0; i != Sy; ++i)
				for (uintMem j = 0; j != Sx; ++j)
					out[i] += v[j] * arr[i][j];

			return out;
		}

		constexpr Matrix& operator*= (const T& v)
		{
			for (uintMem i = 0; i < Sy; ++i)
				for (uintMem j = 0; j < Sx; ++j)
					arr[i][j] *= v;

			return *this;
		}
		constexpr Matrix& operator*= (const Matrix<T, Sx, Sy>& m)
		{
			Matrix res;
			
			for (uintMem i = 0; i < Sy; ++i)
				for (uintMem k = 0; k < Sx; ++k)
					for (uintMem j = 0; j < Sx; ++j)
						res.arr[i][j] += arr[i][k] * m.arr[k][j];

			for (uintMem i = 0; i < Sy; ++i)
				for (uintMem j = 0; j < Sx; ++j)
					arr[i][j] = res.arr[i][j];			

			return *this;
		}

		constexpr bool operator== (const Matrix<T, Sx, Sy>& m) const 
		{ 
			return memcmp(arr, m.arr, sizeof(T) * Sx * Sy) == 0;
		}
		constexpr bool operator!= (const Matrix<T, Sx, Sy>& m) const 
		{
			return memcmp(arr, m.arr, sizeof(T) * Sx * Sy) != 0; 
		}

		constexpr auto operator[](uintMem index) -> T(&)[Sy]
		{
			return arr[index];
		}
		constexpr auto operator[](uintMem index) const -> const T(&)[Sy]
		{
			return arr[index];
		}		

		static constexpr Matrix<T, Sx, Sy> Identity() requires (Sx == Sy)		
		{
			Matrix<T, Sx, Sy> mat;

			for (int i = 0; i < Sx; ++i)
				mat.arr[i][i] = 1;

			return mat;
		}

		static constexpr Matrix TranslationMatrix(Vec3<T> v) requires (Sx == 4) && (Sy == 4)
		{
			return Matrix<T, 4, 4>({
				1, 0, 0, v.x,
				0, 1, 0, v.y,
				0, 0, 1, v.z,
				0, 0, 0, 1,
				});
		}
		template<uintMem S>
		static constexpr Matrix ScalingMatrix(Vector<T, S> v) requires (Sx == Sy) && (S <= Sx)
		{
			Matrix identity = Matrix<T, Sx, Sy>::Identity();
			for (uintMem i = 0; i < S; ++i)
				identity[i][i] = v[i];

			return identity;			
		}
		static constexpr Matrix ScalingMatrix(T v) requires (Sx == Sy)
		{
			Matrix identity = Matrix<T, Sx, Sy>::Identity();
			for (uintMem i = 0; i < Sx; ++i)
				identity[i][i] = v;

			return identity;			
		}
		static constexpr Matrix RotationMatrix(Quat<T> q) requires (Sx == 4) && (Sy == 4)
		{
			const T xx = q.x * q.x;
			const T yy = q.y * q.y;
			const T zz = q.z * q.z;
			const T xy = q.x * q.y;
			const T xz = q.x * q.z;
			const T yz = q.y * q.z;
			const T wx = q.w * q.x;
			const T wy = q.w * q.y;
			const T wz = q.w * q.z;
			return Matrix({
				1 - 2 * yy - 2 * zz, 2 * xy - 2 * wz, 2 * xz + 2 * wy, 0,
				2 * xy + 2 * wz, 1 - 2 * xx - 2 * zz, 2 * yz - 2 * wx, 0,
				2 * xz - 2 * wy, 2 * yz + 2 * wx, 1 - 2 * xx - 2 * yy, 0,
				0, 0, 0, 1
				});
		}
		static constexpr Matrix RotationMatrixAxisX(T radians) requires (Sx == 4) && (Sy == 4)
		{
			const T sin = Math::Sin(radians);
			const T cos = Math::Cos(radians);
			return Matrix({
				1,   0,   0,   0,
				0, cos,-sin,   0,
				0, sin, cos,   0,
				0,   0,   0,   1
				});
		}
		static constexpr Matrix RotationMatrixAxisY(T radians) requires (Sx == 4) && (Sy == 4)
		{
			const T sin = Math::Sin(radians);
			const T cos = Math::Cos(radians);
			return Matrix({
				 cos,   0, sin,  0,
				   0,   1,   0,  0,
				-sin,   0, cos,  0,
				   0,   0,   0,  1
				});
		}
		static constexpr Matrix RotationMatrixAxisZ(T radians) requires (Sx == 4) && (Sy == 4)
		{
			const T sin = Math::Sin(radians);
			const T cos = Math::Cos(radians);
			return Matrix({
				cos,-sin,   0,   0,
				sin, cos,   0,   0,
				  0,   0,   1,   0,
				  0,   0,   0,   1
				});
		}

		//Input z is the view-space depth and is linearly mapped from [near, far] to clip-space z [-1, 1].
		//Input w is normally 1 and is preserved in the output; therefore no perspective divide is needed for ordinary points.
		static constexpr Matrix<T, 4, 4> OrthographicProjection(T left, T right, T bottom, T top, T near, T far) requires (Sx == 4) && (Sy == 4)
		{
			T rml = right - left;
			T tmb = top - bottom;
			T fmn = far - near;
			Matrix m({
				T(2) / rml, T(0), T(0), T(0),
				T(0), T(2) / tmb, T(0), T(0),
				T(0), T(0), T(2) / fmn, T(0),
				-(right + left) / rml, -(top + bottom) / tmb, (far + near) / fmn, T(1),
				});
			m.Transpose();
			return m;
		}
		//Before multiplying, provide a clip-space homogeneous vector. Its z component is clip-space depth in [-1, 1].
		//After multiplying, divide x, y, and z by w for arbitrary homogeneous inputs; with input w == 1, w remains 1.
		static constexpr Matrix<T, 4, 4> ReverseOrthographicProjection(T left, T right, T bottom, T top, T near, T far) requires (Sx == 4) && (Sy == 4)
		{
			return Matrix<T, 4, 4>({
				(right - left) / T(2), T(0), T(0), (right + left) / T(2),
				T(0), (top - bottom) / T(2), T(0), (top + bottom) / T(2),
				T(0), T(0), (far - near) / T(2), -(far + near) / T(2),
				T(0), T(0), T(0), T(1),
				});
		}
		//After multiplying a view-space vector, divide the output x, y, and z by the output w to obtain normalized device coordinates.
		//The output z is nonlinear clip-space depth, and output w is the input view-space z. No multiplication by w is needed.
		static constexpr Matrix<T, 4, 4> PerspectiveProjection(T fov, T aspectRatio, T near, T far) requires (Sx == 4) && (Sy == 4)
		{
			T S = T(1) / Math::Tan(fov / T(2));

			return Matrix<T, 4, 4>({
				S	, T(0)				, T(0)							, T(0),
				T(0), S * aspectRatio	, T(0)							, T(0),
				T(0), T(0)				, (far + near) / (far - near)	,-2 * near * far / (far - near),
				T(0), T(0)				, 1	, 0
				});
		}
		//Before multiplying, provide a clip-space homogeneous vector with its nonlinear depth in z and homogeneous scale in w.
		//After multiplying, divide the output x, y, and z by the output w to recover the Cartesian view-space point.
		//Do not multiply by w before or after applying this matrix.
		static constexpr Matrix<T, 4, 4> ReversePerspectiveProjection(T fov, T aspectRatio, T near, T far) requires (Sx == 4) && (Sy == 4)
		{
			T S = T(1) / Math::Tan(fov / T(2));

			return Matrix<T, 4, 4>({
				T(1) / S, T(0), T(0), T(0),
				T(0), T(1) / (S * aspectRatio), T(0), T(0),
				T(0), T(0), T(0), T(1),
				T(0), T(0), -(far - near) / (T(2) * near * far), (far + near) / (T(2) * near * far)
				});
		}
	};	
	
	template<typename T>
	using Mat2 = Matrix<T, 2, 2>;
	template<typename T>
	using Mat3 = Matrix<T, 3, 3>;
	template<typename T>
	using Mat4 = Matrix<T, 4, 4>;

	using Mat2f = Matrix<float, 2, 2>;
	using Mat2d = Matrix<double, 2, 2>;
	using Mat3f = Matrix<float, 3, 3>;
	using Mat3d = Matrix<double, 3, 3>;
	using Mat4f = Matrix<float, 4, 4>;
	using Mat4d = Matrix<double, 4, 4>;

	template struct BLAZE_API Matrix<float, 2, 2>;
	template struct BLAZE_API Matrix<double, 2, 2>;
	template struct BLAZE_API Matrix<float, 3, 3>;
	template struct BLAZE_API Matrix<double, 3, 3>;
	template struct BLAZE_API Matrix<float, 4, 4>;
	template struct BLAZE_API Matrix<double, 4, 4>;
}