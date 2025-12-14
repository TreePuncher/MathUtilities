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

	float3 v0{ 0, 1, 0 };
	float3 v1{ 0, 0, 1 };

	float res = v0.dot(v1);

	std::print("V0[0, 1, 0] . V1[0, 0, 1]\n");
	std::print("Result {}\n", res);
	std::print("Expected {}\n", 0);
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

	auto translation = TranslationMatrix({ 1, 2, 3 });

	auto orientation = //Quaternion2Matrix(Quaternion(0, r, r));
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

	auto result = float3{ 10, 10, 10 } *(Quaternion(0, r, r) * float3(1, 0, 1));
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

	float2x2 up = I.Slice<uint2{ 0, 0 }, uint2{ 1, 1 }>();
	float2x2 ur = I.Slice<uint2{ 2, 0 }, uint2{ 3, 1 }>();
	float2x2 ll = I.Slice<uint2{ 0, 2 }, uint2{ 1, 3 }>();
	float2x2 lr = I.Slice<uint2{ 2, 2 }, uint2{ 3, 3 }>();

	up.Det();
}

int main(const int argsN, const char* argsV[])
{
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