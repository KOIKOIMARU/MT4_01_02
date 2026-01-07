#include <Novice.h>
#include <cmath>
#include <cstring>

const char kWindowTitle[] = "LE2B_06_コイズミ_リョウ_MT4_01_02[確認課題]";

//-------------------------
// 構造体
//-------------------------
struct Vector3 {
    float x, y, z;
};

struct Matrix4x4 {
    float m[4][4];
};

//-------------------------
// 関数
//-------------------------
static float Length(const Vector3& v) {
    return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

static Vector3 Normalize(const Vector3& v) {
    float len = Length(v);
    if (len < 1e-6f) { return { 0, 0, 0 }; }
    return { v.x / len, v.y / len, v.z / len };
}

static float Dot(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static Vector3 Cross(const Vector3& a, const Vector3& b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

static Matrix4x4 Transpose(const Matrix4x4& a) {
    Matrix4x4 t{};
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            t.m[r][c] = a.m[c][r];
        }
    }
    return t;
}


static Matrix4x4 Identity() {
    Matrix4x4 r{};
    r.m[0][0] = 1.0f; r.m[1][1] = 1.0f; r.m[2][2] = 1.0f; r.m[3][3] = 1.0f;
    return r;
}

// 画面に行列を表示
static void MatrixScreenPrintf(int x, int y, const Matrix4x4& mat, const char* label) {
    const int kRowHeight = 20;
    Novice::ScreenPrintf(x, y, "%s", label);
    for (int row = 0; row < 4; row++) {
        Novice::ScreenPrintf(
            x, y + kRowHeight * (row + 1),
            "% .3f % .3f % .3f % .3f",
            mat.m[row][0], mat.m[row][1], mat.m[row][2], mat.m[row][3]
        );
    }
}


// fromベクトルの向きからtoベクトルの向きへ回転させる回転行列を作成
Matrix4x4 DirectionToDirection(const Vector3& from, const Vector3& to) {
    Vector3 f = Normalize(from);
    Vector3 t = Normalize(to);

    // どちらかがゼロベクトルなら回転不能なので単位行列
    if (Length(f) < 1e-6f || Length(t) < 1e-6f) {
        return Identity();
    }

    float c = Dot(f, t);
    // 数値誤差対策でクランプ
    if (c > 1.0f) c = 1.0f;
    if (c < -1.0f) c = -1.0f;

    // 同じ向き（ほぼ回転なし）
    if (c > 1.0f - 1e-6f) {
        return Identity();
    }

    // 逆向き（180度回転）は軸が一意に決まらないので、適当な直交軸を作る
    if (c < -1.0f + 1e-6f) {


        Vector3 ref{};
        if (std::fabs(f.x) > 0.99f && std::fabs(f.y) < 1e-4f && std::fabs(f.z) < 1e-4f) {
            Matrix4x4 R = Identity();
            R.m[0][0] = -1.0f;
            R.m[1][1] = 1.0f;
            R.m[2][2] = -1.0f;
            return R;
        } else {
            ref = { 0.0f, 0.0f, 1.0f };
        }

        if (std::fabs(Dot(f, Normalize(ref))) > 0.99f) {
            ref = { 0.0f, 1.0f, 0.0f };
        }

        Vector3 axis = Normalize(Cross(f, ref)); // from に直交する軸
        float x = axis.x, y = axis.y, z = axis.z;

        // 180度回転
        Matrix4x4 R = Identity();
        R.m[0][0] = -1 + 2 * x * x;
        R.m[0][1] = 2 * x * y;
        R.m[0][2] = 2 * x * z;

        R.m[1][0] = 2 * y * x;
        R.m[1][1] = -1 + 2 * y * y;
        R.m[1][2] = 2 * y * z;

        R.m[2][0] = 2 * z * x;
        R.m[2][1] = 2 * z * y;
        R.m[2][2] = -1 + 2 * z * z;

        return R;
    }


    // Rodriguesの回転公式
    Vector3 v = Cross(f, t);           // 回転軸 * sin(theta) の長さを含む
    float s = Length(v);               // sin(theta)
    Vector3 axis = { v.x / s, v.y / s, v.z / s }; // 単位軸

    float x = axis.x, y = axis.y, z = axis.z;
    float oneMinusC = 1.0f - c;

    Matrix4x4 R = Identity();

    R.m[0][0] = c + x * x * oneMinusC;
    R.m[0][1] = x * y * oneMinusC - z * s;
    R.m[0][2] = x * z * oneMinusC + y * s;

    R.m[1][0] = y * x * oneMinusC + z * s;
    R.m[1][1] = c + y * y * oneMinusC;
    R.m[1][2] = y * z * oneMinusC - x * s;

    R.m[2][0] = z * x * oneMinusC - y * s;
    R.m[2][1] = z * y * oneMinusC + x * s;
    R.m[2][2] = c + z * z * oneMinusC;

    return R;
}

//-------------------------
// WinMain
//-------------------------
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

    Novice::Initialize(kWindowTitle, 1280, 720);

    char keys[256] = { 0 };
    char preKeys[256] = { 0 };

    Vector3 from0 = Normalize(Vector3{ 1.0f, 0.7f, 0.5f });
    Vector3 to0 = Vector3{ -from0.x, -from0.y, -from0.z };

    Vector3 from1 = Normalize(Vector3{ -0.6f, 0.9f, 0.2f });
    Vector3 to1 = Normalize(Vector3{ 0.4f, 0.7f, -0.5f });

    Matrix4x4 rotateMatrix0 = DirectionToDirection(
        Normalize(Vector3{ -1.0f, 0.0f, 0.0f }),
        Normalize(Vector3{ 1.0f, 0.0f, 0.0f })
    );
    Matrix4x4 rotateMatrix1 = DirectionToDirection(from0, to0);
    Matrix4x4 rotateMatrix2 = DirectionToDirection(from1, to1);

    while (Novice::ProcessMessage() == 0) {
        Novice::BeginFrame();

        memcpy(preKeys, keys, 256);
        Novice::GetHitKeyStateAll(keys);

        //====================
        // Draw 
        //====================
        Novice::ScreenPrintf(20, 20, "DirectionToDirection test");
        MatrixScreenPrintf(20, 60, Transpose(rotateMatrix0), "rotateMatrix0");
        MatrixScreenPrintf(20, 200, Transpose(rotateMatrix1), "rotateMatrix1");
        MatrixScreenPrintf(20, 340, Transpose(rotateMatrix2), "rotateMatrix2");


        Novice::EndFrame();

        if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
            break;
        }
    }

    Novice::Finalize();
    return 0;
}
