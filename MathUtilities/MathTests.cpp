#include "BuildSettings.hpp"
#include "MathUtilities.hpp"
#include <chrono>
#include <print>

using namespace FlexKit;


void VectorHSumTest()
{
	std::print("\n\nVector Horizontal Sum Test\n");

	Vect<33, float, true> v0{};

	size_t testSum = 0;
	for (auto& n : v0)
	{
		size_t x = rand();
		testSum += x;
		n = x;
	}
	
	std::print("Sum of [");
	for (auto n : v0)
		std::print("{}, ", n);

	std::print("]\n");

	auto sum = v0.Sum();
	std::print("sum: {}\n", sum);
	std::print("expected: {}\n", testSum);
}


void VectorHProductTest()
{
	std::print("\n\nVector Horizontal Product Test\n");

	Vect<5, float, true> v0{};

	double expected = 1;
	for (auto& n : v0)
	{
		size_t x = rand() % 5 + 1;
		expected *= x;
		n = x;
	}

	std::print("Product of [");
	for (auto n : v0)
		std::print("{}, ", n);

	std::print("]\n");

	auto product = v0.Product();
	std::print("Product: {}\n", product);
	std::print("expected: {}\n", expected);
}


void VectorMulTest()
{
	std::print("\n\nVector Mul Test\n");

	Vect<5, float, true> v0{};
	Vect<5, float, true> v1{};
	Vect<5, float, true> expected{};

	for (size_t i = 0; i < v0.size(); i++)
	{
		size_t x = rand() % 5 + 1;
		size_t y = rand() % 5 + 1;
		expected[i] = x * y;

		v0[i] = x;
		v1[i] = y;
	}

	auto res = v0 * v1;

	std::print("result: [");
	for (auto n : res)
		std::print("{}, ", n);

	std::print("]\n");

	std::print("expected: [");
	for (auto n : expected)
		std::print("{}, ", n);

	std::print("]\n");
}


void DotProductTest()
{
	std::print("\n\nVector Dot Product Test\n");

	auto rv = rand();
	Vect<4, float, false> v0{ rv, 1, 1, 1 };
	Vect<4, float, false> v1{ 1, 1, 1, 1 };

	float res = v0.dot(v1);
	DebugBreak();

	std::print("V0[0, 1, 0] . V1[0, 0, 1]\n");
	std::print("Result {}\n", res);
	std::print("Expected {}\n", rv + 4);
}


void CrossProductTest()
{
	std::print("\n\nVector Cross Product Test\n");

	float3 x;
	x.x = 1;
	x.y = 0;
	x.z = 0;

	float3 y;
	y.x = 0;
	y.y = 1;
	y.z = 0;

	float3 z = x.cross(y);
	float3 mz = y.cross(x);

	float3 x1 = y.cross(z);
	float3 y1 = z.cross(x);

	std::print("X x Y = [{}, {}, {}]\n", z.x, z.y, z.z);
	std::print("Y x X = [{}, {}, {}]\n", mz.x, mz.y, mz.z);
	std::print("Y x Z = [{}, {}, {}]\n", x1.x, x1.y, x1.z);
	std::print("Z x X = [{}, {}, {}]\n", y1.x, y1.y, y1.z);
}

void MatrixVectorMulTest()
{
	std::print("\n\nMatrix Mul Test\n");

	float4x4 m{
		1, 0, 0, 0, 
		0, 2, 0, 0, 
		0, 0, 3, 0,
		0, 0, 0, 4
	};

	float4 v{ 1, 1, 1, 1 };

	auto res = m * v;

	std::print(
		"Transform:\n"
		"			[ {}, {}, {}, ]\n"
		"			[ {}, {}, {}, ]\n"
		"			[ {}, {}, {} ]\n\n",

		m[0][0], m[0][1], m[0][2],
		m[1][0], m[1][1], m[1][2],
		m[2][0], m[2][1], m[2][2]
	);

	std::print("V: [ {}, {}, {}, {} ]\n", v.x, v.y, v.z, v.w);
	std::print("Result: [ {}, {}, {}, {} ]\n", res.x, res.y, res.z, res.w);
}

void MatrixTransformTest()
{
	std::print("\n\nMatrix Transform Test\n");

	float r = 45;
	auto scale = //ScaleMatrix({ 10, 10, 10 });
		float4x4{
			1, 0, 0, 0,
			0, 1, 0, 0,
			0, 0, 1, 0,
			0, 0, 0, 1
		};

	auto translation = TranslationMatrix({ 1, 0, 0 });

	auto orientation = //Quaternion2Matrix(Quaternion(0, r, 0));
		float4x4{
			1, 0, 0, 0,
			0, 2, 0, 0,
			0, 0, 1, 0,
			0, 0, 0, 1
		};

	auto m = orientation * translation;

	std::print(
		"Transform:\n"
		"			| {}, {}, {}, {}, |\n"
		"			| {}, {}, {}, {}, |\n"
		"			| {}, {}, {}, {}, |\n"
		"			| {}, {}, {}, {}  |\n\n",

		m[0][0], m[0][1], m[0][2], m[0][3],
		m[1][0], m[1][1], m[1][2], m[1][3],
		m[2][0], m[2][1], m[2][2], m[2][3],
		m[3][0], m[3][1], m[3][2], m[3][3]
	);

	float4 v{ 1, 0, 1, 1 };
	float3 res = m * v;

	std::print("v: [ {}, {}, {}, {} ]\n", v.x, v.y, v.z, v.w);

	auto result = float3{ 10, 10, 10 } * (Quaternion(0, r, r) * float3(1, 0, 1));
	std::print("Result: [ {}, {}, {} ]\n", result.x, result.y, result.z);
}

void MatrixInverseTest()
{
	std::print("\n\nMatrix Inverse Test\n");

	constexpr auto I = float4x4{
		1, 2, 0, 1, 
		3, 4, 0, 0, 
		0, 0, 5, 6, 
		1, 0, 7, 8
	};

	auto up = I.Slice<uint2{ 0, 0 }, uint2{ 1, 1 }>();
	auto ur = I.Slice<uint2{ 2, 0 }, uint2{ 3, 1 }>();
	auto ll = I.Slice<uint2{ 0, 2 }, uint2{ 1, 3 }>();
	auto lr = I.Slice<uint2{ 2, 2 }, uint2{ 3, 3 }>();

	up.Det();
}

struct Empty_t{};

int main(const int argsN, const char* argsV[])
{
	Matrix<8, 4, float, true> T{
		1,	 2, 3,	4,	1, 0, 0, 0,
		5,	 3, 7,	8,	0, 1, 0, 0,
		7,	1, 2, 1,	0, 0, 1, 0,
		3,  18, 3, 1,	0, 0, 0, 1,
	};

	auto a = T.Slice < uint2{ 0, 0 }, uint2{ 3, 3 } > ();

	2.0 * a;

	T[1] -= T[0] * T[1][0];
	T[2] -= T[0] * T[2][0];
	T[3] -= T[0] * T[3][0];

	T[1] /= T[1][1];
	T[0] -= T[1] * T[0][1];
	T[2] -= T[1] * T[2][1];
	T[3] -= T[1] * T[3][1];

	T[2] /= T[2][2];
	T[0] -= T[2] * T[0][2];
	T[1] -= T[2] * T[1][2];
	T[3] -= T[2] * T[3][2];

	T[3] /= T[3][3];
	T[0] -= T[3] * T[0][3];
	T[1] -= T[3] * T[1][3];
	T[2] -= T[3] * T[2][3];


	auto i = T.Slice<uint2{ 4, 0 },	uint2{ 7, 3 }>();

	auto r = a * i;
	auto r2 = i * float4{ 1, 1, 1, 1 };
	auto r3 = a * r2;

	/*
	auto nullSpace = Matrix<2, 4, float, true>{
		 3,  8,
		 7,  2,
		-1,  0,
		 0, -1 };

	auto n = Matrix<3, 2, float, true>{
		1, 0, rand(), 
		0, 1, -rand() };

	auto o = Matrix<4, 2, float, true>{
		1, 0, 3, 8, 
		0, 1, 7, 2 };

	auto res = nullSpace * n;
	auto res2 = o * res;


	std::print("{}, {}, {}\n", res2[0, 0], res2[1, 0], res2[2, 0]);
	*/

	//VectorMulTest();
	//VectorHProductTest();
	//VectorHSumTest();
	//DotProductTest();
	//CrossProductTest();
	//MatrixVectorMulTest();
	MatrixTransformTest();
	//MatrixInverseTest();

	return 0;
}