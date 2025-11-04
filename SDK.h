#pragma once
#include <map>

#ifdef _WIN64
#define _pdword      PDWORD64
#define _dword       DWORD64
#define _pvoid		 PVOID64
#define _FLOAT		 double
#define _INT		 signed __int64
#define _UINT		 unsigned __int64
#define _Division 8
#else
#define _pdword       PDWORD
#define _dword        DWORD
#define _pvoid		  PVOID
#define _FLOAT		  float
#define _INT		  signed  int
#define _UINT		  unsigned int
#define _Division 4
#endif

#pragma region Defines
#define DEFAULT_HIT_MATERIAL "mat_head" 
#define LOW_SIGNAL_FREQ 250
#define HIGH_SIGNAL_FREQ 500
#define SIGNAL_LENGTH_MS 100
#define COLLISION_RAY_PIERCABILITY 10
#define RWI_RAY_PIERCABILITY_MASK  0x0F
#define CRY_ALIGN(bytes) __declspec(align(bytes))
#define ReadMemory(Type, dwAddress) *(Type*)((DWORD)dwAddress)
#define ReadAddress(Type, address) (*(Type**)address)
#define fCall(name, type, offset) void name(type value){ *(type*)((DWORD64)this + offset) = value; }
#define get_iCaller_int 4
#define ILINE __forceinline
#define IF(condition, hint)    if (condition)
#define BIT(x) (1<<(x))
#define BIT64(x)  (1ull << (x))
#define CRY_MATH_ASSERT(x)
#define UP_DIRECTION Vec3(0.0f, 0.0f, 1.0f)
#define FORWARD_DIRECTION Vec3(0.0f, 1.0f, 0.0f)
#define VEC_EPSILON (0.05f)
#define RAD_EPSILON (0.01f)
#define DEG2RAD(a)   ((a) * (gf_PI / 180.0f))
#define RAD2DEG(a)   ((a) * (180.0f / gf_PI))
#define DEG2COS(a)   (cos_tpl((a) * (gf_PI / 180.0f)))
#define COS2DEG(a)   (acos_tpl(a) * (180.0f / gf_PI))
#define RAD2HCOS(a)  (cos_tpl((a * 0.5f)))
#define HCOS2RAD(a)  (acos_tpl(a) * 2.0f)
#define DEG2HCOS(a)  (cos_tpl((a * 0.5f) * (gf_PI / 180.0f)))
#define DEG2HSIN(a)  (sin_tpl((a * 0.5f) * (gf_PI / 180.0f)))
#define HCOS2DEG(a)  (acos_tpl(a) * 2.0f * (180.0f / gf_PI))
#define SIGN_MASK(x) ((intptr_t)(x) >> ((sizeof(size_t) * 8) - 1))
#define TANGENT30   0.57735026918962576450914878050196f     // tan(30)
#define TANGENT30_2 0.57735026918962576450914878050196f * 2 // 2*tan(30)
#define LN2         0.69314718055994530941723212145818f     // ln(2)
#define FloatU32ExpMask    (0xFF << 23)

#pragma endregion
#pragma region typedef
typedef unsigned int        EntityId;
typedef signed char         int8;
typedef signed short        int16;
typedef signed int			int32;
typedef signed __int64		int64;
typedef unsigned char		uint8;
typedef unsigned char		BYTE;
typedef unsigned short		uint16;
typedef unsigned int		uint32;
typedef unsigned __int64	uint64;
typedef float               f32;
typedef double              f64;
typedef std::map<INT32, INT32[2]> TWeaponMap;
typedef std::map<const char*, const char*> THitMaterialsMap;
#pragma endregion


static FLOAT clamp(FLOAT X, FLOAT Min, FLOAT Max)
{
	X = (X + Max - fabsf(X - Max)) * 0.5f;
	X = (X + Min + fabsf(X - Min)) * 0.5f;

	return X;
}
static DOUBLE clamp(DOUBLE X, DOUBLE Min, DOUBLE Max)
{
	X = (X + Max - abs(X - Max)) * 0.5f;
	X = (X + Min + abs(X - Min)) * 0.5f;

	return X;
}
static INT FloatU32(const FLOAT x)
{
	union { INT ui; FLOAT f; } cvt;
	cvt.f = x;

	return cvt.ui;
}
static BOOLEAN NumberValid(const FLOAT& x)
{
	INT i = FloatU32(x);
	INT expmask = FloatU32ExpMask;
	INT iexp = i & expmask;
	BOOLEAN invalid = (iexp == expmask);

	if (invalid)
	{
		INT i = 0x7F800001;
		FLOAT fpe = *(FLOAT*)(&i);
	}

	return !invalid;
}

ILINE f32 _sqrt(float number) {
	long i;
	float x2, y;
	const float threehalfs = 1.5F;

	x2 = number * 0.5F;
	y = number;
	i = *(long*)&y;                     // floating point bit level hacking [sic]
	i = 0x5f3759df - (i >> 1);             // Newton's approximation
	y = *(float*)&i;
	y = y * (threehalfs - (x2 * y * y)); // 1st iteration
	y = y * (threehalfs - (x2 * y * y)); // 2nd iteration
	y = y * (threehalfs - (x2 * y * y)); // 3rd iteration

	return 1 / y;
}
ILINE f64 isqrt_tpl(f64 op) { return 1.0 / sqrt(op); }
ILINE f32   fabs_tpl(f32 op) { return fabsf(op); }
ILINE f64   fabs_tpl(f64 op) { return fabs(op); }
ILINE int32 fabs_tpl(int32 op) { int32 mask = op >> 31; return op + mask ^ mask; }
ILINE void  sincos_tpl(f32 angle, f32* pSin, f32* pCos) { *pSin = f32(sin(angle));  *pCos = f32(cos(angle)); }
ILINE void  sincos_tpl(f64 angle, f64* pSin, f64* pCos) { *pSin = f64(sin(angle));  *pCos = f64(cos(angle)); }
ILINE f64 isqrt_safe_tpl(f64 op) { return 1.0 / sqrt(op + DBL_MIN); }
ILINE f32   asin_tpl(f32 op) { return asinf(clamp(op, -1.0f, +1.0f)); }
ILINE f64   asin_tpl(f64 op) { return asin(clamp(op, -1.0, +1.0)); }
ILINE f32   atan_tpl(f32 op) { return atanf(op); }
ILINE f64   atan_tpl(f64 op) { return atan(op); }
ILINE f32   atan2_tpl(f32 op1, f32 op2) { return atan2f(op1, op2); }
ILINE f64   atan2_tpl(f64 op1, f64 op2) { return atan2(op1, op2); }

enum type_zero { ZERO };
enum type_min { VMIN };
enum type_max { VMAX };
enum type_identity { IDENTITY };

template <typename F> struct Vec2_tpl {
	F x, y;
	ILINE Vec2_tpl(type_zero) : x(0), y(0) {}
	ILINE Vec2_tpl(type_min) {};
	ILINE Vec2_tpl(type_max) {};
	explicit ILINE Vec2_tpl(F f) : x(f), y(f) { }
	ILINE Vec2_tpl() {
		Vec2_tpl(0, 0);
	}
	ILINE Vec2_tpl(F xt, F yt) {
		x = xt;
		y = yt;
	}
};
template <typename F> struct Vec3_tpl {
	F x, y, z;
	ILINE Vec3_tpl(type_zero) : x(0), y(0), z(0) {}
	ILINE Vec3_tpl(type_min) {};
	ILINE Vec3_tpl(type_max) {};
	explicit ILINE Vec3_tpl(F f) : x(f), y(f), z(f) { }
	ILINE Vec3_tpl() {
		Vec3_tpl(0, 0, 0);
	}
	ILINE Vec3_tpl(F xt, F yt, F zt) {
		x = xt;
		y = yt;
		z = zt;
	}
	ILINE F GetLength() const { return (F)_sqrt(x * x + y * y + z * z); }
	template<typename T> ILINE F sum(T a) {
		F s = 0;
		for (int i = 0; i < a.size; ++i) s += a[i];
		return s;
	}
	template<typename T> ILINE F dot(T a, T b) { return sum(a * b); }
	ILINE F  distance(Vec3_tpl VecB) { return (F)_sqrt(((x - VecB.x) * (x - VecB.x)) + ((y - VecB.y) * (y - VecB.y)) + ((z - VecB.z) * (z - VecB.z))); }

	ILINE F& operator[](int index) { return ((F*)this)[index]; }
	ILINE F  operator[](int index) const { return ((F*)this)[index]; }

	void operator += (F f) { x += f; y += f; z += f; }
	void operator+=(const Vec3_tpl& vector)
	{
		x += vector.x;
		y += vector.y;
		z += vector.z;
	}
	void operator-=(const Vec3_tpl& vector)
	{
		x -= vector.x;
		y -= vector.y;
		z -= vector.z;
	}
	ILINE Vec3_tpl<F> operator*(F k) const {
		const Vec3_tpl<F> v = *this;
		return Vec3_tpl<F>(v.x * k, v.y * k, v.z * k);
	}
	ILINE Vec3_tpl operator /  (F f) { return Vec3_tpl(x / f, y / f, z / f); }
	ILINE Vec3_tpl& operator = (const Vec3_tpl& source) { x = source.x; y = source.y; z = source.z; return *this; }
	ILINE Vec3_tpl& operator = (const F value) { x = value; y = value; z = value;   return *this; }
	ILINE Vec3_tpl& operator *= (F f) { x *= f; y *= f; z *= f; return *this; }
	ILINE Vec3_tpl& operator /= (F f) { x /= f; y /= f; z /= f; return *this; }

	//ILINE Vec3_tpl ToForwardVector()
	//{
	//	return Vec3_tpl(2 * (v.x * v.y - v.z * w), 2 * (v.y * v.y + w * w) - 1, 2 * (v.z * v.y + v.x * w));
	//}

	ILINE Vec3_tpl Cross(const Vec3_tpl& vec) const
	{
		return Vec3_tpl(y * vec.z - z * vec.y, z * vec.x - x * vec.z, x * vec.y - y * vec.x);
	}

	ILINE friend Vec3_tpl operator + (const Vec3_tpl& vec1, const Vec3_tpl& vec2) { return Vec3_tpl(vec1.x + vec2.x, vec1.y + vec2.y, vec1.z + vec2.z); }
	ILINE friend Vec3_tpl operator + (const Vec3_tpl& vec1, const F* vec2) { return vec1 + Vec3_tpl(vec2); }
	ILINE friend Vec3_tpl operator + (const F* vec1, const Vec3_tpl& vec2) { return Vec3_tpl(vec1) + vec2; }

	ILINE friend Vec3_tpl operator - (const Vec3_tpl& vec1, const Vec3_tpl& vec2) { return Vec3_tpl(vec1.x - vec2.x, vec1.y - vec2.y, vec1.z - vec2.z); }
	ILINE friend Vec3_tpl operator - (const Vec3_tpl& vec1, const F* vec2) { return vec1 - Vec3_tpl(vec2); }
	ILINE friend Vec3_tpl operator - (const F* vec1, const Vec3_tpl& vec2) { return Vec3_tpl(vec1) - vec2; }

	ILINE Vec3_tpl<F>& Set(const F xval, const F yval, const F zval) {
		x = xval; y = yval; z = zval;
		return *this;
	}

	ILINE Vec3_tpl& normalize() {
		F len2 = x * x + y * y + z * z;
		if (len2 > (F)1e-20f) {
			F rlen = _sqrt(len2);
			x *= rlen;
			y *= rlen;
			z *= rlen;
		}
		else Set(0, 0, 1);

		return *this;
	}
	ILINE Vec3_tpl<F> GetNormalized() const {
		FLOAT fInvLen = (FLOAT)isqrt_safe_tpl(x * x + y * y + z * z);
		Vec3_tpl<F> out = *this;
		out.x *= fInvLen;
		out.y *= fInvLen;
		out.z *= fInvLen;
		return out;
	}
};
template <typename F> struct Vec4_tpl {
	F x, y, z, w;
	ILINE Vec4_tpl(type_zero) : x(0), y(0), z(0), w(0) {}
	ILINE Vec4_tpl(type_min) {};
	ILINE Vec4_tpl(type_max) {};
	explicit ILINE Vec4_tpl(F f) : x(f), y(f), z(f), w(f) { }
	ILINE Vec4_tpl() {
		Vec4_tpl(0, 0, 0, 0);
	}
	ILINE Vec4_tpl(F xt, F yt, F zt, F wt) {
		x = xt;
		y = yt;
		z = zt;
		w = wt;
	}
};
template <typename F> struct Quat_tpl {
	Vec3_tpl<F> v;
	F w;
	ILINE  Quat_tpl() {}
	ILINE  Quat_tpl(F angle, const Vec3_tpl<F>& axis) : w(angle), v(axis) {};
	ILINE  Quat_tpl(type_identity) : w(1), v(0, 0, 0) {}

	ILINE  bool operator!=(const Quat_tpl<F>& q) const { return !(*this == q); }
	ILINE  Quat_tpl<F>	operator - () const { return Quat_tpl<F>(-w, -v); };

	ILINE  bool IsEquivalent(const Quat_tpl<F>& q, F e = VEC_EPSILON) const {
		Quat_tpl<F> p = -q;
		bool t0 = (fabs_tpl(v.x - q.v.x) <= e) && (fabs_tpl(v.y - q.v.y) <= e) && (fabs_tpl(v.z - q.v.z) <= e) && (fabs_tpl(w - q.w) <= e);
		bool t1 = (fabs_tpl(v.x - p.v.x) <= e) && (fabs_tpl(v.y - p.v.y) <= e) && (fabs_tpl(v.z - p.v.z) <= e) && (fabs_tpl(w - p.w) <= e);
		t0 |= t1;
		return t0;
	}
	ILINE   void  SetRotationVDir(const Vec3_tpl<F>& vdir) {
		w = (0.70710676908493042f);
		v.x = (vdir.z * 0.70710676908493042f);
		v.y = (0.0f);
		v.z = (0.0f);

		F l = (F)_sqrt(vdir.x * vdir.x + vdir.y * vdir.y);

		if (l > (0.00001)) {
			Vec3_tpl<F> hv;
			hv.x = vdir.x / l;
			hv.y = vdir.y / l + 1.0f;
			hv.z = l + 1.0f;

			F r = (F)_sqrt(hv.x * hv.x + hv.y * hv.y);
			F s = (F)_sqrt(hv.z * hv.z + vdir.z * vdir.z);
			F hacos0 = 0.0;
			F hasin0 = -1.0;

			if (r > (0.00001)) {
				hacos0 = hv.y / r;
				hasin0 = -hv.x / r;
			}
			F hacos1 = hv.z / s;
			F hasin1 = vdir.z / s;
			w = (hacos0 * hacos1);
			v.x = (hacos0 * hasin1);
			v.y = (hasin0 * hasin1);
			v.z = (hasin0 * hacos1);
		}
	}

	Vec3_tpl<F> ToForwardVector()
	{
		return Vec3_tpl<F>(2 * (v.x * v.y - v.z * w), 2 * (v.y * v.y + w * w) - 1, 2 * (v.z * v.y + v.x * w));
	}

	static Quat_tpl<F> CreateRotationVDir(const Vec3_tpl<F>& vdir) {
		Quat_tpl<F> q;
		q.SetRotationVDir(vdir);
		return q;
	}
};
template <typename F> struct QuatT_tpl {
	Quat_tpl<F>   q;
	Vec3_tpl<F> t;
	ILINE  QuatT_tpl() {};
	ILINE  QuatT_tpl(const Vec3_tpl<F>& _t, const Quat_tpl<F>& _q) { q = _q; t = _t; }
	ILINE  QuatT_tpl(type_identity) { q.w = 1; q.v.x = 0; q.v.y = 0; q.v.z = 0; t.x = 0; t.y = 0; t.z = 0; }

};
template <typename F> struct Matrix33_tpl {
	F m00, m01, m02;
	F m10, m11, m12;
	F m20, m21, m22;
	ILINE  Matrix33_tpl() {};
	explicit ILINE Matrix33_tpl<F>(const Quat_tpl<F>& q) {
		Vec3_tpl<F> v2 = q.v + q.v;
		F xx = 1 - v2.x * q.v.x;
		F yy = v2.y * q.v.y;
		F xw = v2.x * q.w;
		F xy = v2.y * q.v.x;
		F yz = v2.z * q.v.y;
		F yw = v2.y * q.w;
		F xz = v2.z * q.v.x;
		F zz = v2.z * q.v.z;
		F zw = v2.z * q.w;
		m00 = 1 - yy - zz;
		m01 = xy - zw;
		m02 = xz + yw;
		m10 = xy + zw;
		m11 = xx - zz;
		m12 = yz - xw;
		m20 = xz - yw;
		m21 = yz + xw;
		m22 = xx - yy;
	}
	template<typename F1> ILINE  Matrix33_tpl(const Matrix33_tpl<F1>& m) {
		m00 = F(m.m00);	m01 = F(m.m01);	m02 = F(m.m02);
		m10 = F(m.m10);	m11 = F(m.m11);	m12 = F(m.m12);
		m20 = F(m.m20);	m21 = F(m.m21);	m22 = F(m.m22);
	}
	ILINE  Matrix33_tpl& operator = (const Matrix33_tpl<F>& m) {
		m00 = m.m00;	m01 = m.m01;	m02 = m.m02;
		m10 = m.m10;	m11 = m.m11;	m12 = m.m12;
		m20 = m.m20;	m21 = m.m21;	m22 = m.m22;
		return *this;
	}
};
template <typename F> struct Matrix34_tpl {
	F m00, m01, m02, m03;
	F m10, m11, m12, m13;
	F m20, m21, m22, m23;

	ILINE Matrix34_tpl() {};
	template<class F1> explicit Matrix34_tpl(const QuatT_tpl<F1>& q) {
		Vec3_tpl<F1> v2 = q.q.v + q.q.v;
		F1 xx = 1 - v2.x * q.q.v.x;		F1 yy = v2.y * q.q.v.y;		F1 xw = v2.x * q.q.w;
		F1 xy = v2.y * q.q.v.x;			F1 yz = v2.z * q.q.v.y;		F1 yw = v2.y * q.q.w;
		F1 xz = v2.z * q.q.v.x;			F1 zz = v2.z * q.q.v.z;		F1 zw = v2.z * q.q.w;
		m00 = F(1 - yy - zz);			m01 = F(xy - zw);			m02 = F(xz + yw);			m03 = F(q.t.x);
		m10 = F(xy + zw);				m11 = F(xx - zz);			m12 = F(yz - xw);			m13 = F(q.t.y);
		m20 = F(xz - yw);				m21 = F(yz + xw);			m22 = F(xx - yy);			m23 = F(q.t.z);
	}
	ILINE Vec3_tpl <F>GetTranslation() const { return Vec3_tpl <F>(m03, m13, m23); }

	ILINE Matrix34_tpl <F>SetTranslation(Vec3_tpl<F>vPos) {
		m03 = F(vPos.x);
		m13 = F(vPos.y);
		m23 = F(vPos.z);
		return *this;
	}
};
template <typename F> struct Matrix44_tpl {
	F m00, m01, m02, m03;
	F m10, m11, m12, m13;
	F m20, m21, m22, m23;
	F m30, m31, m32, m33;

	ILINE Matrix44_tpl() {};
	ILINE void SetZero() {
		m00 = 0;
		m01 = 0;
		m02 = 0;
		m03 = 0;
		m10 = 0;
		m11 = 0;
		m12 = 0;
		m13 = 0;
		m20 = 0;
		m21 = 0;
		m22 = 0;
		m23 = 0;
		m30 = 0;
		m31 = 0;
		m32 = 0;
		m33 = 0;
	}
	ILINE void SetIdentity()
	{
		m00 = 1;
		m01 = 0;
		m02 = 0;
		m03 = 0;
		m10 = 0;
		m11 = 1;
		m12 = 0;
		m13 = 0;
		m20 = 0;
		m21 = 0;
		m22 = 1;
		m23 = 0;
		m30 = 0;
		m31 = 0;
		m32 = 0;
		m33 = 1;
	}
	ILINE Matrix44_tpl(type_zero) { SetZero(); }
	ILINE F& operator[](int index) { return ((F*)this)[index]; }
	ILINE F  operator[](int index) const { return ((F*)this)[index]; }
};
template <typename F>ILINE F CallFunction(_pvoid BaseClass, INT vIndex)
{
	_pdword* vPointer = (_pdword*)BaseClass;
	_pdword vFunction = *vPointer;
	_dword dwAddress = vFunction[vIndex / _Division];
	return (F)(dwAddress);
}
template <typename F>ILINE F Function(void* base, _dword index)
{
	return (*(F**)base)[index];
}
template <typename F>ILINE F vFunCall(DWORD64 dwAddress) { return (F)(dwAddress); }
template <class F1, class F2>ILINE Vec3_tpl<F1> operator*(const Matrix33_tpl<F2>& m, const Vec3_tpl<F1>& p) {
	Vec3_tpl<F1> tp;
	tp.x = F1(m.m00 * p.x + m.m01 * p.y + m.m02 * p.z);
	tp.y = F1(m.m10 * p.x + m.m11 * p.y + m.m12 * p.z);
	tp.z = F1(m.m20 * p.x + m.m21 * p.y + m.m22 * p.z);
	return tp;
}
template <class F, class F2> Vec3_tpl<F> operator*(const QuatT_tpl<F>& q, const Vec3_tpl<F2>& v) {
	Vec3_tpl<F> out, r2;
	r2.x = (q.q.v.y * v.z - q.q.v.z * v.y) + q.q.w * v.x;
	r2.y = (q.q.v.z * v.x - q.q.v.x * v.z) + q.q.w * v.y;
	r2.z = (q.q.v.x * v.y - q.q.v.y * v.x) + q.q.w * v.z;
	out.x = (r2.z * q.q.v.y - r2.y * q.q.v.z);
	out.x += out.x + v.x + q.t.x;
	out.y = (r2.x * q.q.v.z - r2.z * q.q.v.x);
	out.y += out.y + v.y + q.t.y;
	out.z = (r2.y * q.q.v.x - r2.x * q.q.v.y);
	out.z += out.z + v.z + q.t.z;
	return out;
}
template <class F> Vec3_tpl<F> operator*(const Matrix34_tpl<F>& m, const Vec3_tpl<F>& p) {
	Vec3_tpl<F> tp;
	tp.x = m.m00 * p.x + m.m01 * p.y + m.m02 * p.z + m.m03;
	tp.y = m.m10 * p.x + m.m11 * p.y + m.m12 * p.z + m.m13;
	tp.z = m.m20 * p.x + m.m21 * p.y + m.m22 * p.z + m.m23;
	return tp;
}
template <class F> Matrix34_tpl<F> operator * (const Matrix34_tpl<F>& l, const Matrix34_tpl<F>& r) {
	Matrix34_tpl<F> m;
	m.m00 = l.m00 * r.m00 + l.m01 * r.m10 + l.m02 * r.m20;
	m.m10 = l.m10 * r.m00 + l.m11 * r.m10 + l.m12 * r.m20;
	m.m20 = l.m20 * r.m00 + l.m21 * r.m10 + l.m22 * r.m20;
	m.m01 = l.m00 * r.m01 + l.m01 * r.m11 + l.m02 * r.m21;
	m.m11 = l.m10 * r.m01 + l.m11 * r.m11 + l.m12 * r.m21;
	m.m21 = l.m20 * r.m01 + l.m21 * r.m11 + l.m22 * r.m21;
	m.m02 = l.m00 * r.m02 + l.m01 * r.m12 + l.m02 * r.m22;
	m.m12 = l.m10 * r.m02 + l.m11 * r.m12 + l.m12 * r.m22;
	m.m22 = l.m20 * r.m02 + l.m21 * r.m12 + l.m22 * r.m22;
	m.m03 = l.m00 * r.m03 + l.m01 * r.m13 + l.m02 * r.m23 + l.m03;
	m.m13 = l.m10 * r.m03 + l.m11 * r.m13 + l.m12 * r.m23 + l.m13;
	m.m23 = l.m20 * r.m03 + l.m21 * r.m13 + l.m22 * r.m23 + l.m23;
	return m;
}

typedef Vec2_tpl<float>			Vec2;
typedef Vec3_tpl<float>			Vec3;
typedef Vec4_tpl<float>			Vec4;
typedef Quat_tpl<float>			Quat;
typedef QuatT_tpl<float>		QuatT;
typedef Quat_tpl<float>			quaternionf;
typedef Matrix33_tpl<float>		Matrix33;
typedef Matrix34_tpl<float>		Matrix34;
typedef Matrix44_tpl<FLOAT>		Matrix44;
template <class T> struct Color_tpl;
typedef Color_tpl<uint8> ColorB;
typedef Color_tpl<float> ColorF;

template <class T> struct Color_tpl
{
	T	r, g, b, a;
	inline Color_tpl() {};
	Color_tpl(T _x, T _y, T _z, T _w) {};
	Color_tpl(T _x, T _y, T _z) {};
	Color_tpl(const unsigned int abgr) {};
	Color_tpl(const f32 c) {};
	Color_tpl(const ColorF& c) {};
	Color_tpl(const Vec3& c, f32 fAlpha) {};
};
template<> inline Color_tpl<f32>::Color_tpl(f32 _x, f32 _y, f32 _z, f32 _w)
{
	r = _x; g = _y; b = _z; a = _w;
}
template<> inline Color_tpl<f32>::Color_tpl(f32 _x, f32 _y, f32 _z)
{
	r = _x; g = _y; b = _z; a = 1.f;
}
template<> inline Color_tpl<uint8>::Color_tpl(uint8 _x, uint8 _y, uint8 _z, uint8 _w)
{
	r = _x; g = _y; b = _z; a = _w;
}
template<> inline Color_tpl<uint8>::Color_tpl(uint8 _x, uint8 _y, uint8 _z)
{
	r = _x; g = _y; b = _z; a = 255;
}
template<> inline Color_tpl<f32>::Color_tpl(const unsigned int abgr)
{
	r = (abgr & 0xff) / 255.0f;
	g = ((abgr >> 8) & 0xff) / 255.0f;
	b = ((abgr >> 16) & 0xff) / 255.0f;
	a = ((abgr >> 24) & 0xff) / 255.0f;
}
template<> inline Color_tpl<uint8>::Color_tpl(const unsigned int c) { *(unsigned int*)(&r) = c; }
template<> inline Color_tpl<f32>::Color_tpl(const float c)
{
	r = c;	g = c;	b = c;	a = c;
}
template<> inline Color_tpl<uint8>::Color_tpl(const float c)
{
	r = (uint8)(c * 255);	g = (uint8)(c * 255);	b = (uint8)(c * 255);	a = (uint8)(c * 255);
}
template<> inline Color_tpl<f32>::Color_tpl(const ColorF& c)
{
	r = c.r;	g = c.g;	b = c.b;	a = c.a;
}
template<> inline Color_tpl<uint8>::Color_tpl(const ColorF& c) {
	r = (uint8)(c.r * 255);	g = (uint8)(c.g * 255);	b = (uint8)(c.b * 255);	a = (uint8)(c.a * 255);
}
template<> inline Color_tpl<f32>::Color_tpl(const Vec3& c, float fAlpha)
{
	r = c.x;	g = c.y;	b = c.z;	a = fAlpha;
}
template<> inline Color_tpl<uint8>::Color_tpl(const Vec3& c, float fAlpha)
{
	r = (uint8)(c.x * 255);	g = (uint8)(c.y * 255);	b = (uint8)(c.z * 255);	a = (uint8)(fAlpha * 255);
}

struct STextDrawContext
{
	unsigned int m_fxIdx;
	Vec2  m_size;
	float m_widthScale;
	float m_clipX;
	float m_clipY;
	float m_clipWidth;
	float m_clipHeight;
	bool m_proportional;
	bool m_sizeIn800x600;
	bool m_clippingEnabled;
	bool m_framed;
	ColorB m_colorOverride;
	int m_drawTextFlags;
	STextDrawContext() : m_fxIdx(0), m_clipX(0), m_clipY(0), m_clipWidth(0), m_clipHeight(0), m_proportional(true), m_sizeIn800x600(true), m_clippingEnabled(false), m_framed(false), m_colorOverride(0, 0, 0, 0) {}
};
class Color
{
public:
	int a, r, g, b;

	Color()
	{
		Color(0, 0, 0, 0);
	}
	Color(int a, int r, int g, int b)
	{
		this->a = a;
		this->r = r;
		this->g = g;
		this->b = b;
	}
	Color(int r, int g, int b)
	{
		this->a = 255;
		this->r = r;
		this->g = g;
		this->b = b;
	}
	Color(unsigned long color)
	{
		this->b = (color & 0xff);
		this->g = ((color >> 8) & 0xff);
		this->r = ((color >> 16) & 0xff);
		this->a = ((color >> 24) & 0xff);
	}
	inline f32* Base()
	{
		f32 fColor[3];
		fColor[0] = this->r / 255.0f;
		fColor[1] = this->g / 255.0f;
		fColor[2] = this->b / 255.0f;
		return &fColor[0];
	}

	inline f32 rBase() const { return this->r / 255.0f; }
	inline f32 gBase() const { return this->g / 255.0f; }
	inline f32 bBase() const { return this->b / 255.0f; }
	inline f32 aBase() const { return this->a / 255.0f; }

	inline operator unsigned long() const
	{
		return (a << 24) | (r << 16) | (g << 8) | b;
	}
};
struct AABB {
	Vec3 min;
	Vec3 max;
	ILINE Vec3 GetCenter() const { return (min + max) * 0.5f; }
	ILINE bool IsReset() const { return min.x > max.x; }
	ILINE void Reset() { min = Vec3(1e15f);  max = Vec3(-1e15f); }
};

enum TextFlags : unsigned char
{
	TEXT_LEFT = 0 << 0,
	TEXT_RIGHT = 1 << 1,
	TEXT_CENTERED_X = 1 << 2,
	TEXT_CENTERED_Y = 1 << 3,
	TEXT_CENTERED = 1 << 2 | 1 << 3,
};
enum EUIDRAWHORIZONTAL
{
	UIDRAWHORIZONTAL_LEFT,
	UIDRAWHORIZONTAL_CENTER,
	UIDRAWHORIZONTAL_RIGHT
};

enum EUIDRAWVERTICAL
{
	UIDRAWVERTICAL_TOP,
	UIDRAWVERTICAL_CENTER,
	UIDRAWVERTICAL_BOTTOM
};