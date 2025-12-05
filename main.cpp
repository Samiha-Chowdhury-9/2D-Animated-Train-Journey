#include <windows.h>
#include <GL/glut.h>
#include <GL/glu.h>
#include <math.h>
#include <vector>
#include <cmath>
#include <cstdlib>   // For rand()
#include <ctime>     // For time()
#define PI 3.14159265358979323846
#define MAX_DROPS 1000

// For left windmill
const float windmill1X = -11.4f;
const float windmill1Y = 5.0f;
const float windmillRadius = 1.5f; // Adjust as needed

// For right windmill
const float windmill2X = 13.0f;
const float windmill2Y = 5.0f;
float dropX[MAX_DROPS];
float dropY[MAX_DROPS];
int totalDrops = 0;
bool isRaining = false;
float waterLevel = -18.0f; // Adjust as needed for your scene
bool hasRained = false;
int scene = 0; // 0 = first, 1 = second, 2 = third, 3 = fourth
// Global variable for train movement
float trainMove = 0.0f;

float cloud1Position = -20.0f;
float cloud2Position = -10.0f;
float cloud1Speed = 0.05f;
float cloud2Speed = 0.07f;

float sunPosition = -15.0f;  // Start below horizon
float sunY = -15.0f;
float sunRiseSpeed = 0.07f;
bool isRising = false;

float skyColorR = 0.2f;
float skyColorG = 0.3f;
float skyColorB = 0.6f;
// Tree movement variables
float tree1X = 5.0f;
float tree2X = 10.0f;
float tree3X = 15.0f;
float tree4X = 5.0f;
float tree5X = 10.0f;
float tree6X = 15.0f;
float treeMoveSpeed = 0.5f;
// Shaking effect variables
bool isShaking = false;
float shakeIntensity = 0.0f;
float shakeTimer = 0.0f;
float shakeDuration = 3.0f;  // 3 seconds of shaking
float shakeOffsetX = 0.0f;
float shakeOffsetY = 0.0f;

//Sam
float _move = 10.0f;
float _angle1 = 0.0f;
float p = -10; // For cloud movement
float _angle = 0.0f;
int sisNight = 0;
float angle = 0.0f;  // For leaf swaying animation
bool windmillMoving = true;
bool treeMoving = true;
bool cloudMoving = true;
//----sam------------



// --- Animation & State Variables  3rd scene---
float mTrainX = 40.0f;
float mWaterAnim = 0.0f;
float mLeafSway = 0.0f;
float mFlowerSway = 0.0f;
float mCloud1X = 10.0f;
float mCloud2X = -8.0f;
float mBird1X = -8.0f;
float mBird2X = 15.0f;
float mSunY = 14.0f;
int   mSceneMode = 0;

// --- Mouse/Keyboard Interaction Toggles ---
bool mIsTrainMoving = true;
bool mAreTreesSwaying = true;
bool mAreFlowersSwaying = true;
bool mIsFountainOn = true;
bool mIsBird1Moving = true;
bool mIsBird2Moving = true;
int  mWindowWidth = 1500;
int  mWindowHeight = 1000;

// --- Particle System Data (Splashes & Smoke) ---
#define MAX_SPLASHES 100
#define MAX_SMOKE_PUFFS 100

float mSplashX[MAX_SPLASHES];
float mSplashY[MAX_SPLASHES];
float mSplashRadius[MAX_SPLASHES];
float mSplashAlpha[MAX_SPLASHES];
int   mSplashActive[MAX_SPLASHES];
int   mSplashCount = 0;

float mSmokeX[MAX_SMOKE_PUFFS];
float mSmokeY[MAX_SMOKE_PUFFS];
float mSmokeRadius[MAX_SMOKE_PUFFS];
float mSmokeAlpha[MAX_SMOKE_PUFFS];
int   mSmokeActive[MAX_SMOKE_PUFFS];
int   mActiveSmokePuffs = 0;

//-------------------------------------

//-----------------scene 4 --------------------

bool rtrainMoving = true;
float rtrainSpeed = 0.06f;

int rship = -750, window = 0, blx = 0, bly = 0, c1 = 0, c2 = 0, rboatX = 950;
float rcloud1X = 200, rcloud2X = 500, rcloud3X = 1200;
bool rshipMoving = false, rboatMoving = false;
bool isNight = false;


const float SCALE_X = 40.0f / 1500.0f;
const float SCALE_Y = 40.0f / 1000.0f;
const float OFFSET_X = -20.0f;
const float OFFSET_Y = -20.0f;

//------------------------------------------------------

// --- Helper Drawing Functions ---

// Function to draw a generic circle
// ID1: AdrawCircle
void AdrawCircle(float radius, float xc, float yc, float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++)
    {
        float pi = 3.1415926535f;
        float A = (i * 2 * pi) / 200;
        float x = radius * cos(A);
        float y = radius * sin(A);
        glVertex2f(x + xc, y + yc);
    }
    glEnd();
}

// Function to draw a generic rectangle
// ID2: AdrawRectangle
void AdrawRectangle(float x1, float y1, float x2, float y2, float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

// --- Scene Elements ---

// ID3: AdrawAnimatedCloud
void AdrawAnimatedCloud(float xOffset, float yOffset) {
    float x, y;
    glPushMatrix();
    glTranslatef(xOffset, yOffset, 0.0f);

    // Cloud left circle
    glPushMatrix();
    glTranslatef(-0.7f, 0.8f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(0.8f, 0.8f, 0.8f);
    for (float i = 0; i <= 2 * M_PI; i += 0.01) {
        x = 1.5f * cos(i);
        y = 1.0f * sin(i);
        glVertex2f(x, y);
    }
    glEnd();
    glPopMatrix();

    // Cloud middle circle
    glPushMatrix();
    glTranslatef(-0.2f, 1.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(0.9f, 0.9f, 0.9f);
    for (float i = 0; i <= 2 * M_PI; i += 0.01) {
        x = 2.0f * cos(i);
        y = 1.2f * sin(i);
        glVertex2f(x, y);
    }
    glEnd();
    glPopMatrix();

    // Cloud right circle
    glPushMatrix();
    glTranslatef(0.7f, 0.8f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(0.8f, 0.8f, 0.8f);
    for (float i = 0; i <= 2 * M_PI; i += 0.01) {
        x = 1.5f * cos(i);
        y = 1.0f * sin(i);
        glVertex2f(x, y);
    }
    glEnd();
    glPopMatrix();

    glPopMatrix();
}


// ID4: AdrawPhoneBox
void AdrawPhoneBox(float x, float y) {
    // Phone box body
    glColor3f(0.9f, 0.9f, 0.9f);
    AdrawRectangle(x-0.3f, y, x+0.3f, y+1.0f, 0.9f, 0.9f, 0.9f);
    // Outline
    glColor3f(0.2f, 0.2f, 0.2f);
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x-0.3f, y);
    glVertex2f(x+0.3f, y);
    glVertex2f(x+0.3f, y+1.0f);
    glVertex2f(x-0.3f, y+1.0f);
    glEnd();
    // Red phone sign
    glColor3f(1.0f, 0.0f, 0.0f);
    AdrawRectangle(x-0.1f, y+0.7f, x+0.1f, y+0.9f, 1.0f, 0.0f, 0.0f);
}
 // ID5: AdrawAnimatedSun
void AdrawAnimatedSun(float x, float y) {
    // Sun glow (outer ring)
    glColor3f(0.93f, 0.47f, 0.47f);
    glBegin(GL_TRIANGLE_FAN);
    for (float i = 0; i <= 2 * M_PI; i += 0.01) {
        float glowX = 1.0f * cos(i);
        float glowY = 1.0f * sin(i);
        glVertex2f(x + glowX, y + glowY);
    }
    glEnd();

    // Sun core
    glColor3f(0.93f, 0.47f, 0.47f);
    glBegin(GL_TRIANGLE_FAN);
    for (float i = 0; i <= 2 * M_PI; i += 0.01) {
        float coreX = 2.0f * cos(i);
        float coreY = 2.0f * sin(i);
        glVertex2f(x + coreX, y + coreY);
    }
    glEnd();

    // Sun rays
    glColor3f(0.93f, 0.47f, 0.47f);
    glLineWidth(2);
    glBegin(GL_LINES);
    for (int i = 0; i < 15; i++) {
        float angle = i * 30 * M_PI / 180.0f;
        float rayStartX = x + 2.0f * cos(angle);
        float rayStartY = y + 2.0f * sin(angle);
        float rayEndX = x + 3.0f * cos(angle);
        float rayEndY = y + 3.0f * sin(angle);
        glVertex2f(rayStartX, rayStartY);
        glVertex2f(rayEndX, rayEndY);
    }
    glEnd();
}
// Function to draw morning sky with sun and clouds

 //ID6: AdrawMorningSky
void AdrawMorningSky()
{
    // Sky gradient (dynamic colors based on sun position)
    glBegin(GL_QUADS);
    // Bottom sky (dynamic color)
    glColor3f(skyColorR * 0.8f, skyColorG * 0.6f, skyColorB * 0.4f);
    glVertex2f(-20, 0);
    glVertex2f(20, 0);
    // Top sky (dynamic color)
    glColor3f(skyColorR, skyColorG, skyColorB);
    glVertex2f(20, 20);
    glVertex2f(-20, 20);
    glEnd();

    // Animated sun (only draw if sun is above horizon)
    if (sunY > -5) {
        AdrawAnimatedSun(sunPosition, sunY);
    }
}
// ID7: AsunriseUpdate
void AsunriseUpdate(int value) {
    if (isRising) {
        sunY += sunRiseSpeed;
        sunPosition += sunRiseSpeed * 0.5f; // Move diagonally

        // Update sky colors during sunrise
        if (sunY < 0) {
            // Dark to light blue transition
            skyColorR = 0.2f + (sunY + 15.0f) * 0.02f;
            skyColorG = 0.3f + (sunY + 15.0f) * 0.025f;
            skyColorB = 0.6f + (sunY + 15.0f) * 0.025f;
        } else if (sunY < 5) {
            // Light blue to bright blue
            skyColorR = 0.5f + sunY * 0.1f;
            skyColorG = 0.7f + sunY * 0.06f;
            skyColorB = 1.0f;
        }
        if (sunY >= 10) {
            isRising = false;
        }

    }

    glutPostRedisplay();
    glutTimerFunc(16, AsunriseUpdate, 0);
}

// ID8: AdrawHills
void AdrawHills()
{
    // Background hills
    glColor3f(0.3f, 0.5f, 0.2f);
    glBegin(GL_POLYGON);
    glVertex2f(-20, -5);
    glVertex2f(20, -5);
    glVertex2f(20, 5);
    glVertex2f(15, 8);
    glVertex2f(10, 6);
    glVertex2f(5, 9);
    glVertex2f(0, 7);
    glVertex2f(-5, 10);
    glVertex2f(-10, 8);
    glVertex2f(-15, 11);
    glVertex2f(-20, 9);
    glEnd();

    // Foreground hills
    glColor3f(0.4f, 0.6f, 0.3f);
    glBegin(GL_POLYGON);
    glVertex2f(-20, -8);
    glVertex2f(20, -8);
    glVertex2f(20, -5);
    glVertex2f(15, -2);
    glVertex2f(10, -4);
    glVertex2f(5, -1);
    glVertex2f(0, -3);
    glVertex2f(-5, 0);
    glVertex2f(-10, -2);
    glVertex2f(-15, 1);
    glVertex2f(-20, -1);
    glEnd();
}
// ID9: AdrawTree
void AdrawTree(float x, float y, float size) {
    // Tree trunk
    glColor3f(0.4f, 0.2f, 0.1f);
    glBegin(GL_POLYGON);
    glVertex2f(x - 0.2f * size, y);
    glVertex2f(x + 0.2f * size, y);
    glVertex2f(x + 0.2f * size, y + 2 * size);
    glVertex2f(x - 0.2f * size, y + 2 * size);
    glEnd();

    // Tree leaves
    glColor3f(0.2f, 0.5f, 0.2f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++) {
        float pi = 3.1415926535f;
        float A = (i * 2 * pi) / 200;
        float x_pos = 1.5f * size * cos(A);
        float y_pos = 1.5f * size * sin(A);
        glVertex2f(x_pos + x, y_pos + y + 2.5f * size);
    }
    glEnd();
}

// ID10: AdrawLampPost

void AdrawLampPost(float x, float y)
{
    // Lamp post base
    glColor3f(0.3f, 0.3f, 0.3f);
    AdrawRectangle(x - 0.1f, y, x + 0.1f, y + 3, 0.3f, 0.3f, 0.3f);

    // Lamp post outline
    glColor3f(0.2f, 0.2f, 0.2f);
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x - 0.1f, y);
    glVertex2f(x + 0.1f, y);
    glVertex2f(x + 0.1f, y + 3);
    glVertex2f(x - 0.1f, y + 3);
    glEnd();

    // Lamp head
    glColor3f(0.8f, 0.8f, 0.8f);
    AdrawCircle(0.3f, x, y + 3.3f, 0.8f, 0.8f, 0.8f);

    // Lamp head outline
    glColor3f(0.6f, 0.6f, 0.6f);
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 200; i++)
    {
        float pi = 3.1415926535f;
        float A = (i * 2 * pi) / 200;
        float x_pos = 0.3f * cos(A);
        float y_pos = 0.3f * sin(A);
        glVertex2f(x_pos + x, y_pos + y + 3.3f);
    }
    glEnd();

    // Light glow (morning light)
    glColor3f(1.0f, 1.0f, 0.8f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++)
    {
        float pi = 3.1415926535f;
        float A = (i * 2 * pi) / 200;
        float x_pos = 0.5f * cos(A);
        float y_pos = 0.5f * sin(A);
        glVertex2f(x_pos + x, y_pos + y + 3.3f);
    }
    glEnd();
}
//  train signal light (red/green)
// ID11: AdrawTrainSignal
void AdrawTrainSignal(float x, float y, bool isRed) {
    // Pole
    glColor3f(0.2f, 0.2f, 0.2f); // Dark grey pole
    AdrawRectangle(x - 0.05f, y, x + 0.05f, y + 2.0f, 0.2f, 0.2f, 0.2f);

    // Signal head
    glColor3f(0.3f, 0.3f, 0.3f); // Darker grey for the signal box
    AdrawRectangle(x - 0.15f, y + 1.8f, x + 0.15f, y + 2.2f, 0.3f, 0.3f, 0.3f);

    // Lights
    if (isRed) {
        AdrawCircle(0.1f, x, y + 2.05f, 1.0f, 0.0f, 0.0f); // Red light
        AdrawCircle(0.08f, x, y + 1.95f, 0.1f, 0.1f, 0.1f); // Dim green
    } else {
        AdrawCircle(0.1f, x, y + 2.05f, 0.0f, 1.0f, 0.0f); // Green light
        AdrawCircle(0.08f, x, y + 1.95f, 0.1f, 0.1f, 0.1f); // Dim red
    }
}

// platform bench
// ID12: AdrawBench
void AdrawBench(float x, float y) {
    // Seat (brown)
    glColor3f(0.5f, 0.3f, 0.1f);
    AdrawRectangle(x - 0.7f, y, x + 0.7f, y + 0.3f, 0.5f, 0.3f, 0.1f);

    // Legs (darker brown)
    glColor3f(0.3f, 0.2f, 0.05f);
    AdrawRectangle(x - 0.6f, y - 0.5f, x - 0.5f, y, 0.3f, 0.2f, 0.05f);
    AdrawRectangle(x + 0.5f, y - 0.5f, x + 0.6f, y, 0.3f, 0.2f, 0.05f);

    // Backrest (brown)
    glColor3f(0.5f, 0.3f, 0.1f);
    AdrawRectangle(x - 0.7f, y + 0.3f, x + 0.7f, y + 0.8f, 0.5f, 0.3f, 0.1f);
}

//  platform
// ID13: AdrawPlatform

void AdrawPlatform()
{
    // Main platform
    AdrawRectangle(-20, -20, 20, -12, 0.6f, 0.6f, 0.6f);

    // Platform outline
    glColor3f(0.4f, 0.4f, 0.4f);
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-20, -20);
    glVertex2f(20, -20);
    glVertex2f(20, -12);
    glVertex2f(-20, -12);
    glEnd();

    // Platform edge markings
    for (int i = -20; i <= 20; i += 2)
    {
        glColor3f(0.8f, 0.8f, 0.8f);
        glLineWidth(1);
        glBegin(GL_LINES);
        glVertex2f(i, -20);
        glVertex2f(i, -12);
        glEnd();
    }

    // Platform safety line
    glColor3f(0.9f, 0.0f, 0.0f);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(-20, -14);
    glVertex2f(20, -14);
    glEnd();

    // Add benches on the platform
    AdrawBench(-10.0f, -11.5f);
    AdrawBench(-2.0f, -11.5f);
    AdrawBench(6.0f, -11.5f);

    // Add phone boxes at both corners
    AdrawPhoneBox(-14.5f, -13.0f); // left corner
    AdrawPhoneBox(14.5f, -13.0f);  // right corner

    // Add train signal lights on the platform (adjust Y to be above platform)
    AdrawTrainSignal(-14.0f, -12.0f, true); // Red signal
    AdrawTrainSignal(10.0f, -12.0f, false); // Green signal

    // Add more lamp posts along the platform
    AdrawLampPost(-19, -12);
    AdrawLampPost(1, -12);
    AdrawLampPost(4, -12);
    AdrawLampPost(8, -12);
    AdrawLampPost(12, -12);
    AdrawLampPost(16, -12);
    AdrawLampPost(19, -12);
}

//  main station building
// ID14: AstationMainBuilding
void AstationMainBuilding()
{
    // Main building structure (cream colored) - Made wider for central clock
    AdrawRectangle(-18, -12, 0, 0, 0.95f, 0.9f, 0.8f); // Extended x-range to 0

    // Building outline
    glColor3f(0.3f, 0.3f, 0.3f);
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-18, -12);
    glVertex2f(0, -12);
    glVertex2f(0, 0);
    glVertex2f(-18, 0);
    glEnd();

    // Roof
    AdrawRectangle(-18.2f, 0, 0.2f, 1, 0.4f, 0.2f, 0.1f); // Extended x-range for roof

    // Roof outline
    glColor3f(0.2f, 0.1f, 0.05f);
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-18.2f, 0);
    glVertex2f(0.2f, 0);
    glVertex2f(0.2f, 1);
    glVertex2f(-18.2f, 1);
    glEnd();
}

//  station entrance
// ID15: AstationEntrance
void AstationEntrance()
{
    // Main entrance arch - moved to align with new wider building
    glColor3f(0.6f, 0.6f, 0.6f);
    glBegin(GL_POLYGON);
    glVertex2f(-12, -12); // Adjusted x
    glVertex2f(-8, -12);  // Adjusted x
    glVertex2f(-8, -6);
    glVertex2f(-12, -6);
    glEnd();

    // Entrance arch outline
    glColor3f(0.3f, 0.3f, 0.3f);
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-12, -12);
    glVertex2f(-8, -12);
    glVertex2f(-8, -6);
    glVertex2f(-12, -6);
    glEnd();

    // Entrance door
    glColor3f(0.2f, 0.1f, 0.05f);
    glBegin(GL_POLYGON);
    glVertex2f(-11.5f, -12); // Adjusted x
    glVertex2f(-8.5f, -12);  // Adjusted x
    glVertex2f(-8.5f, -8);
    glVertex2f(-11.5f, -8);
    glEnd();

    // Door outline
    glColor3f(0.1f, 0.05f, 0.02f);
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-11.5f, -12);
    glVertex2f(-8.5f, -12);
    glVertex2f(-8.5f, -8);
    glVertex2f(-11.5f, -8);
    glEnd();

    // Door handle
    AdrawCircle(0.05f, -8.8f, -10, 0.8f, 0.6f, 0.2f); // Adjusted x
}

//  windows
// ID16: AdrawWindow
void AdrawWindow(float x, float y, float width, float height)
{
    // Window frame
    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();

    // Window glass
    glColor3f(0.7f, 0.8f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(x + 0.05f, y + 0.05f);
    glVertex2f(x + width - 0.05f, y + 0.05f);
    glVertex2f(x + width - 0.05f, y + height - 0.05f);
    glVertex2f(x + 0.05f, y + height - 0.05f);
    glEnd();

    // Window outline
    glColor3f(0.3f, 0.3f, 0.3f);
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();

    // Window cross bars
    glColor3f(0.3f, 0.3f, 0.3f);
    glLineWidth(1);
    glBegin(GL_LINES);
    // Vertical bar
    glVertex2f(x + width / 2, y);
    glVertex2f(x + width / 2, y + height);
    // Horizontal bar
    glVertex2f(x, y + height / 2);
    glVertex2f(x + width, y + height / 2);
    glEnd();
}

// station sign
// ID17: AstationSign
void AstationSign()
{
    // Sign background - moved to middle-left
    AdrawRectangle(-8.5, -2, -12, -0.5f, 0.1f, 0.1f, 0.1f);

    // Sign outline
    glColor3f(0.05f, 0.05f, 0.05f);
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-8.5, -2);
    glVertex2f(-12, -2);
    glVertex2f(-8.5, -0.5f);
    glVertex2f(-12, -0.5f);
    glEnd();

    // Sign text area (white)
    AdrawRectangle(-8.8f, -1.8f, -11.8f, -0.7f, 1.0f, 1.0f, 1.0f);

    // Sign text outline
    glColor3f(0.8f, 0.8f, 0.8f);
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-8.5f, -1.8f);
    glVertex2f(-12.0f, -1.8f);
    glVertex2f(-12.0f, -0.7f);
    glVertex2f(-8.5f, -0.7f);
    glEnd();
}

// Function to draw clock tower
// ID18: AclockTower
void AclockTower()
{
    // Tower base - positioned centrally on the wider building
    AdrawRectangle(-4.0f, 0, -2.5f, 5, 0.8f, 0.8f, 0.8f); // Adjusted x-range and height

    // Tower outline
    glColor3f(0.4f, 0.4f, 0.4f);
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-4.0f, 0);
    glVertex2f(-2.5f, 0);
    glVertex2f(-2.5f, 5);
    glVertex2f(-4.0f, 5);
    glEnd();

    // Clock face - Made larger and centered
    AdrawCircle(1.0f, -3.25f, 3.0f, 1.0f, 1.0f, 1.0f); // Adjusted radius and y-center

    // Clock outline
    glColor3f(0.2f, 0.2f, 0.2f);
    glLineWidth(2); // Thicker outline
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 200; i++)
    {
        float pi = 3.1415926535f;
        float A = (i * 2 * pi) / 200;
        float x = 1.0f * cos(A); // Use new radius
        float y = 1.0f * sin(A); // Use new radius
        glVertex2f(x - 3.25f, y + 3.0f); // Use new center
    }
    glEnd();

    // Clock hands
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2); // Thicker hands
    glBegin(GL_LINES);
    // Hour hand
    glVertex2f(-3.25f, 3.0f);
    glVertex2f(-3.25f + 0.4f * cos(M_PI / 6 * 9), 3.0f + 0.4f * sin(M_PI / 6 * 9)); // Example time: 9 o'clock
    // Minute hand
    glVertex2f(-3.25f, 3.0f);
    glVertex2f(-3.25f + 0.7f * cos(M_PI / 6 * 10.5), 3.0f + 0.7f * sin(M_PI / 6 * 10.5)); // Example time: 10:30
    glEnd();

    // Clock center
    AdrawCircle(0.05f, -3.25f, 3.0f, 0.0f, 0.0f, 0.0f); // Larger center dot
}
//  platform canopy
// ID19: AplatformCanopy
void AplatformCanopy()
{
    // Canopy structure - moved to middle-left, adjusted for wider building
    AdrawRectangle(-18, -4, 0, -3, 0.6f, 0.6f, 0.6f);

    // Canopy outline
    glColor3f(0.3f, 0.3f, 0.3f);
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-18, -4);
    glVertex2f(0, -4);
    glVertex2f(0, -3);
    glVertex2f(-18, -3);
    glEnd();

    // Canopy supports - adjusted for wider building
    for (float i = -17.0f; i <= -1.0f; i += 2.0f) // Iterating over new width
    {
        glColor3f(0.4f, 0.4f, 0.4f);
        glLineWidth(2);
        glBegin(GL_LINES);
        glVertex2f(i, -12);
        glVertex2f(i, -4);
        glEnd();
    }
}

//  decorative elements
// ID20: AdecorativeElements
void AdecorativeElements()
{
    // Corner pillars - adjusted for wider building
    AdrawRectangle(-18.1f, -12, -17.9f, 0, 0.7f, 0.7f, 0.7f);
    AdrawRectangle(-0.1f, -12, 0.1f, 0, 0.7f, 0.7f, 0.7f); // New right pillar

    // Pillar outlines
    glColor3f(0.4f, 0.4f, 0.4f);
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-18.1f, -12);
    glVertex2f(-17.9f, -12);
    glVertex2f(-17.9f, 0);
    glVertex2f(-18.1f, 0);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glVertex2f(-0.1f, -12);
    glVertex2f(0.1f, -12);
    glVertex2f(0.1f, 0);
    glVertex2f(-0.1f, 0);
    glEnd();

    // Decorative arches above windows - adjusted for wider building and entrance
    // Windows on left side
    AdrawWindow(-17, -8, 0.8f, 1);
    AdrawWindow(-15, -8, 0.8f, 1);

    AdrawWindow(-17, -5, 0.8f, 1);
    AdrawWindow(-15, -5, 0.8f, 1);

    AdrawWindow(-17, -2, 0.8f, 1);
    AdrawWindow(-15, -2, 0.8f, 1);

    // Windows on right side of entrance (relative to the new wider building)
    AdrawWindow(-7.0f, -8, 0.8f, 1);
    AdrawWindow(-5.0f, -8, 0.8f, 1);
    AdrawWindow(-3.0f, -8, 0.8f, 1);
    AdrawWindow(-1.0f, -8, 0.8f, 1);

    AdrawWindow(-7.0f, -5, 0.8f, 1);
    AdrawWindow(-5.0f, -5, 0.8f, 1);
    AdrawWindow(-3.0f, -5, 0.8f, 1);
    AdrawWindow(-1.0f, -5, 0.8f, 1);

    AdrawWindow(-7.0f, -2, 0.8f, 1);
    AdrawWindow(-5.0f, -2, 0.8f, 1);
    AdrawWindow(-3.0f, -2, 0.8f, 1);


}

// ground
// ID21: AdrawGround
void AdrawGround()
{
    AdrawRectangle(-20, -20, 20, -19, 0.3f, 0.3f, 0.3f);

    // Ground outline
    glColor3f(0.2f, 0.2f, 0.2f);
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-20, -20);
    glVertex2f(20, -20);
    glVertex2f(20, -19);
    glVertex2f(-20, -19);
    glEnd();
}

// Train Wheel
// ID22: AdrawTrainWheel
void AdrawTrainWheel(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(2.0f, 2.0f, 1.0f);

    // Wheel whole - medium cool gray
    AdrawCircle(0.2f, 0, 0, 130/255.0f, 138/255.0f, 140/255.0f);

    // Wheel inner - medium-dark gray
    AdrawCircle(0.15f, 0, 0, 90/255.0f, 92/255.0f, 97/255.0f);

    // Wheel inner - medium cool gray
    AdrawCircle(0.05f, 0, 0, 130/255.0f, 138/255.0f, 140/255.0f);

    glPopMatrix();
}

// Train Window
// ID23: AdrawTrainWindow
void AdrawTrainWindow(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);

    // Whole body - off-black
    glColor3ub(44, 48, 51);
    glBegin(GL_POLYGON);
    glVertex2f(-11.26f, -13.55f);
    glVertex2f(-9.67f, -13.55f);
    glVertex2f(-9.68f, -14.28f);
    glVertex2f(-11.26f, -14.29f);
    glEnd();

    // Window shades - dark slate gray
    glColor3ub(64, 69, 71);
    glBegin(GL_POLYGON);
    glVertex2f(-11.26f, -14.05f);
    glVertex2f(-10.82f, -13.55f);
    glVertex2f(-10.69f, -13.55f);
    glVertex2f(-11.26f, -14.16f);
    glEnd();

    glColor3ub(64, 69, 71);
    glBegin(GL_POLYGON);
    glVertex2f(-10.25f, -13.55f);
    glVertex2f(-10.04f, -13.55f);
    glVertex2f(-10.54f, -14.29f);
    glVertex2f(-10.86f, -14.29f);
    glEnd();

    glColor3ub(64, 69, 71);
    glBegin(GL_POLYGON);
    glVertex2f(-10.2f, -14.29f);
    glVertex2f(-9.98f, -14.29f);
    glVertex2f(-9.68f, -13.9f);
    glVertex2f(-9.68f, -13.78f);
    glEnd();

    glPopMatrix();
}

// Smaller Train Window
// ID24: AdrawTrainWindowLittle
void AdrawTrainWindowLittle(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(0.55f, 0.55f, 1.0f);

    // Whole body - off-black
    glColor3ub(44, 48, 51);
    glBegin(GL_POLYGON);
    glVertex2f(-11.28f, -13.55f);
    glVertex2f(-9.67f, -13.53f);
    glVertex2f(-9.68f, -14.28f);
    glVertex2f(-11.26f, -14.29f);
    glEnd();

    // Window shades - dark slate gray
    glColor3ub(64, 69, 71);
    glBegin(GL_POLYGON);
    glVertex2f(-11.28f, -14.05f);
    glVertex2f(-10.82f, -13.53f);
    glVertex2f(-10.69f, -13.54f);
    glVertex2f(-11.27f, -14.16f);
    glEnd();

    glColor3ub(64, 69, 71);
    glBegin(GL_POLYGON);
    glVertex2f(-10.25f, -13.53f);
    glVertex2f(-10.04f, -13.53f);
    glVertex2f(-10.54f, -14.29f);
    glVertex2f(-10.86f, -14.29f);
    glEnd();

    glColor3ub(64, 69, 71);
    glBegin(GL_POLYGON);
    glVertex2f(-10.2f, -14.29f);
    glVertex2f(-9.98f, -14.29f);
    glVertex2f(-9.68f, -13.9f);
    glVertex2f(-9.68f, -13.78f);
    glEnd();

    glPopMatrix();
}

// Train Door
// ID25: AdrawTrainDoor
void AdrawTrainDoor(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(0.68f, 1.0f, 1.0f);

    // 2ND DOOR Body - light, desaturated blue-gray
    glColor3ub(204, 204, 214);
    glBegin(GL_POLYGON);
    glVertex2f(-5.74f, -14.91f);
    glVertex2f(-4.4f, -14.91f);
    glVertex2f(-4.35f, -16.92f);
    glVertex2f(-5.73f, -16.94f);
    glEnd();

    // 2ND DOOR Body outline - dark, muted gray
    glLineWidth(3);
    glBegin(GL_LINE_LOOP);
    glColor3ub(69, 69, 76);
    glVertex2f(-5.74f, -14.91f);
    glVertex2f(-4.35f, -14.91f);
    glVertex2f(-4.35f, -16.92f);
    glVertex2f(-5.73f, -16.92f);
    glEnd();

    // 2ND DOOR MIDDLE - dark, muted gray
    glLineWidth(3);
    glBegin(GL_LINES);
    glColor3ub(69, 69, 76);
    glVertex2f(-5.0352f,-14.90373f);
    glVertex2f(-5.04115f,-16.92493f);
    glEnd();

    // Door window - dark charcoal gray
    glColor3ub(51, 56, 61);
    glBegin(GL_POLYGON);
    glVertex2f(-5.53f, -15.09f);
    glVertex2f(-5.24f, -15.09f);
    glVertex2f(-5.24f, -15.99f);
    glVertex2f(-5.53f, -15.99f);
    glEnd();

    glColor3ub(51, 56, 61);
    glBegin(GL_POLYGON);
    glVertex2f(-4.88f, -15.09f);
    glVertex2f(-4.61f, -15.09f);
    glVertex2f(-4.61f, -15.99f);
    glVertex2f(-4.88f, -15.99f);
    glEnd();

    glPopMatrix();
}

// Train Compartment
//ID26: AdrawTrainCompartment
void AdrawTrainCompartment(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);

    // Holding together piece in the middle of two compartment
    glColor3ub(64, 69, 71);
    glBegin(GL_POLYGON);
    glVertex2f(-3.76f, -13.66f);
    glVertex2f(-3.52f, -13.69f);
    glVertex2f(-3.5f, -16.95f);
    glVertex2f(-3.75f, -16.96f);
    glEnd();

    // Compartment wheels
    AdrawTrainWheel(-2.5,-17.7,0);
    AdrawTrainWheel(-1.7,-17.7,0);
    AdrawTrainWheel(-0.9,-17.7,0);
    AdrawTrainWheel(-0.1,-17.7,0);

    AdrawTrainWheel(6.5,-17.7,0);
    AdrawTrainWheel(7.3,-17.7,0);
    AdrawTrainWheel(8.1,-17.7,0);
    AdrawTrainWheel(8.9,-17.7,0);

    // Second compartment - body - red
    glColor3ub(204, 82, 71);
    glBegin(GL_POLYGON);
    glVertex2f(-3.52f, -13.18f);
    glVertex2f(-3.5f, -17.47f);
    glVertex2f(9.66f, -17.41f);
    glVertex2f(9.66f, -13.14f);
    glEnd();

    // Second compartment upper part - salmon red
    glColor3ub(220, 110, 99);
    glBegin(GL_POLYGON);
    glVertex2f(-3.52f, -13.18f);
    glVertex2f(-3.52f, -13.69f);
    glVertex2f(9.67f, -13.62f);
    glVertex2f(9.66f, -13.14f);
    glEnd();

    // Second compartment grey streak body - medium gray with a slight blue tint
    glColor3ub(128, 138, 140);
    glBegin(GL_POLYGON);
    glVertex2f(9.66437f,-14.51572f);
    glVertex2f(9.66f, -15.17f);
    glVertex2f(-3.49f, -15.21f);
    glVertex2f(-3.51f, -14.57f);
    glEnd();

    // Second compartment grey streak middle - lavender gray
    glColor3ub(204, 204, 214);
    glBegin(GL_POLYGON);
    glVertex2f(-3.51f, -14.66f);
    glVertex2f(-3.5f, -14.77f);
    glVertex2f(9.67f, -14.69f);
    glVertex2f(9.66f, -14.59f);
    glEnd();

    // Second compartment second lowest part - brick red
    glColor3ub(178, 69, 69);
    glBegin(GL_POLYGON);
    glVertex2f(9.68f, -16.91f);
    glVertex2f(9.68f, -17.19f);
    glVertex2f(-3.5f, -17.24f);
    glVertex2f(-3.5f, -16.95f);
    glEnd();

    // Second compartment lowest part - gray
    glColor3ub(51, 51, 51);
    glBegin(GL_POLYGON);
    glVertex2f(9.68f, -17.19f);
    glVertex2f(9.66f, -17.41f);
    glVertex2f(-3.5f, -17.47f);
    glVertex2f(-3.5f, -17.24f);
    glEnd();

    // Second compartment doors
    AdrawTrainDoor(1.0f, 0.0f, 0.0f);
    AdrawTrainDoor(12.3f, 0.0f, 0.0f);

    // Second compartment windows upper
    AdrawTrainWindow(9.5f, 0.0f, 0.0f);
    AdrawTrainWindow(11.5f, 0.0f, 0.0f);
    AdrawTrainWindow(13.5f, 0.0f, 0.0f);
    AdrawTrainWindow(15.5f, 0.0f, 0.0f);
    AdrawTrainWindow(17.5f, 0.0f, 0.0f);

    // Second compartment windows lower
    AdrawTrainWindowLittle(4.4f,-8.5f,0.0f);
    AdrawTrainWindowLittle(5.4f,-8.5f,0.0f);
    AdrawTrainWindow(11.5f,-2.0f,0.0f);
    AdrawTrainWindow(13.5f,-2.0f,0.0f);
    AdrawTrainWindow(15.5f,-2.0f,0.0f);
    AdrawTrainWindowLittle(12.3f,-8.5f,0.0f);
    AdrawTrainWindowLittle(13.3f,-8.5f,0.0f);

    glPopMatrix();
}
// Whole Train
// ID27: AdrawWholeTrain
void AdrawWholeTrain(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(trainMove, 0.0f, 0.0f);
    glTranslatef(x, y, z);

    AdrawTrainWheel(-15.8f,-17.7f,0.0f);
    AdrawTrainWheel(-15.0f,-17.7f,0.0f);
    AdrawTrainWheel(-14.2f,-17.7f,0.0f);
    AdrawTrainWheel(-13.4f,-17.7f,0.0f);

    AdrawTrainWheel(-4.5f,-17.7f,0.0f);
    AdrawTrainWheel(-5.3f,-17.7f,0.0f);
    AdrawTrainWheel(-6.1f,-17.7f,0.0f);
    AdrawTrainWheel(-6.9f,-17.7f,0.0f);

    // Train body - red
    glColor3ub(204, 82, 71);
    glBegin(GL_POLYGON);
    glVertex2f(-16.92f, -17.53f);
    glVertex2f(-16.89f, -17.31f);
    glVertex2f(-16.91f, -17.01f);
    glVertex2f(-16.47f, -15.82f);
    glVertex2f(-15.19f, -14.39f);
    glVertex2f(-13.41f, -13.24f);
    glVertex2f(-3.76f, -13.21f);
    glVertex2f(-3.74f, -17.5f);
    glEnd();

    // Lowest part grey
    glColor3ub(51, 51, 51);
    glBegin(GL_POLYGON);
    glVertex2f(-16.89f, -17.53f);
    glVertex2f(-16.89f, -17.31f);
    glVertex2f(-3.74f, -17.25f);
    glVertex2f(-3.74f, -17.5f);
    glEnd();

    // 2nd lowest part - brick red
    glColor3ub(178, 69, 69);
    glBegin(GL_POLYGON);
    glVertex2f(-3.74f, -17.25f);
    glVertex2f(-3.75f, -16.96f);
    glVertex2f(-16.91f, -17.01f);
    glVertex2f(-16.89f, -17.31f);
    glEnd();

    // Train front window body - off-black
    glColor3ub(44, 48, 51);
    glBegin(GL_POLYGON);
    glVertex2f(-15.19f, -14.39f);
    glVertex2f(-14.03f, -14.42f);
    glVertex2f(-14.03f, -15.81f);
    glVertex2f(-16.47f, -15.81f);
    glEnd();

    // Train front window shade - dark slate gray
    glColor3ub(64, 69, 71);
    glBegin(GL_POLYGON);
    glVertex2f(-15.06f, -14.38f);
    glVertex2f(-14.77f, -14.39f);
    glVertex2f(-15.8f, -15.8f);
    glVertex2f(-16.33f, -15.78f);
    glEnd();

    glColor3ub(64, 69, 71);
    glBegin(GL_POLYGON);
    glVertex2f(-14.33f, -14.4f);
    glVertex2f(-14.12f, -14.4f);
    glVertex2f(-14.93f, -15.77f);
    glVertex2f(-15.34f, -15.78f);
    glEnd();

    // Train upper shade - salmon pink
    glColor3ub(220, 110, 99);
    glBegin(GL_POLYGON);
    glVertex2f(-13.41f, -13.24f);
    glVertex2f(-3.76f, -13.21f);
    glVertex2f(-3.74f, -13.66f);
    glVertex2f(-14.04f, -13.69f);
    glEnd();

    // Grey streak in front - medium gray with a slight blue tint
    glColor3ub(128, 138, 140);
    glBegin(GL_POLYGON);
    glVertex2f(-11.7f, -15.22f);
    glVertex2f(-10.86f, -14.59f);
    glVertex2f(-3.75f, -14.54f);
    glVertex2f(-3.74f, -15.2f);
    glEnd();

    // Middle light grey streak in front - lavender gray
    glColor3ub(204, 204, 214);
    glBegin(GL_POLYGON);
    glVertex2f(-3.75f, -14.64f);
    glVertex2f(-3.75f, -14.73f);
    glVertex2f(-11.1f, -14.76f);
    glVertex2f(-10.97f, -14.66f);
    glEnd();

    // Windows
    AdrawTrainWindow(0.3f,0.0f,0.0f);
    AdrawTrainWindow(2.3f,0.0f,0.0f);
    AdrawTrainWindow(4.3f,0.0f,0.0f);
    AdrawTrainWindow(2.3f,-2.0f,0.0f);
    AdrawTrainWindow(0.3f,-2.0f,0.0f);
    AdrawTrainWindowLittle(-0.0f,-8.5f,0.0f);
    AdrawTrainWindowLittle(-1.0f,-8.5f,0.0f);

    // Front door body - salmon pink
    glColor3ub(220, 110, 99);
    glBegin(GL_POLYGON);
    glVertex2f(-13.33f, -14.95f);
    glVertex2f(-12.37f, -14.93f);
    glVertex2f(-12.36f, -16.78f);
    glVertex2f(-13.31f, -16.77f);
    glEnd();

    // Front door body outline - reddish-brown
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glColor3ub(154, 77, 69);
    glVertex2f(-13.33f, -14.95f);
    glVertex2f(-12.37f, -14.95f);
    glVertex2f(-12.37f, -16.78f);
    glVertex2f(-13.33f, -16.78f);
    glEnd();

    // Front door glass - off black
    glColor3ub(44, 48, 51);
    glBegin(GL_POLYGON);
    glVertex2f(-13.16f, -15.05f);
    glVertex2f(-12.52f, -15.04f);
    glVertex2f(-12.52f, -15.95f);
    glVertex2f(-13.17f, -15.96f);
    glEnd();

    // Front door glass shade - slate gray
    glColor3ub(64, 69, 71);
    glBegin(GL_POLYGON);
    glVertex2f(-12.91f, -15.05f);
    glVertex2f(-12.77f, -15.05f);
    glVertex2f(-13.17f, -15.51f);
    glVertex2f(-13.17f, -15.51f);
    glEnd();

    glColor3ub(64, 69, 71);
    glBegin(GL_POLYGON);
    glVertex2f(-12.52f, -15.1f);
    glVertex2f(-12.52f, -15.37f);
    glVertex2f(-12.75f, -15.95f);
    glVertex2f(-12.93f, -15.95f);
    glEnd();

    AdrawTrainDoor(-1.0f,0.0f,0.0f);

    AdrawTrainCompartment(0.0f,0.0f,0.0f);
    AdrawTrainCompartment(13.4f,0.0f,0.0f);
    AdrawTrainCompartment(26.8f,0.0f,0.0f);
    AdrawTrainCompartment(40.2f,0.0f,0.0f);
    AdrawTrainCompartment(53.6f,0.0f,0.0f);

    glPopMatrix();
}

// Rail Track
// ID28: AdrawRailTrack
void AdrawRailTrack(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);

    int numSegments = 60; // Increased number of ties for longer track visibility
    float xOffset = 1.0f; // Distance between each tie

    for (int i = 0; i < numSegments; ++i) {
        float dx = i * xOffset; // Offset for this segment

        // Brown part front - russet
        glColor3ub(126, 80, 55);
        glBegin(GL_POLYGON);
        glVertex2f(-10.3f + dx, -18.28f);
        glVertex2f(-10.1f + dx, -18.28f);
        glVertex2f(-10.09f + dx, -18.35f);
        glVertex2f(-10.3f + dx, -18.35f);
        glEnd();

        // Brown part front outline - black
        glLineWidth(1);
        glBegin(GL_LINE_LOOP);
        glColor3ub(0, 0, 0);
        glVertex2f(-10.3f + dx, -18.28f);
        glVertex2f(-10.1f + dx, -18.28f);
        glVertex2f(-10.09f + dx, -18.35f);
        glVertex2f(-10.3f + dx, -18.35f);
        glEnd();

        // Brown part upper - russet
        glColor3ub(126, 80, 55);
        glBegin(GL_POLYGON);
        glVertex2f(-10.3f + dx, -18.28f);
        glVertex2f(-9.83f + dx, -17.48f);
        glVertex2f(-9.66f + dx, -17.48f);
        glVertex2f(-10.1f + dx, -18.28f);
        glEnd();

        // Brown part upper outline - black
        glLineWidth(1);
        glBegin(GL_LINE_LOOP);
        glColor3ub(0, 0, 0);
        glVertex2f(-10.3f + dx, -18.28f);
        glVertex2f(-9.83f + dx, -17.48f);
        glVertex2f(-9.66f + dx, -17.48f);
        glVertex2f(-10.1f + dx, -18.28f);
        glEnd();

        // Brown part side - russet
        glColor3ub(126, 80, 55);
        glBegin(GL_POLYGON);
        glVertex2f(-10.1f + dx, -18.28f);
        glVertex2f(-10.09f + dx, -18.35f);
        glVertex2f(-9.64f + dx, -17.56f);
        glVertex2f(-9.66f + dx, -17.48f);
        glEnd();

        // Brown part side outline - black
        glLineWidth(1);
        glBegin(GL_LINE_LOOP);
        glColor3ub(0, 0, 0);
        glVertex2f(-10.1f + dx, -18.28f);
        glVertex2f(-10.09f + dx, -18.35f);
        glVertex2f(-9.64f + dx, -17.56f);
        glVertex2f(-9.66f + dx, -17.48f);
        glEnd();

        // Black points on two part
        glPointSize(4);
        glBegin(GL_POINTS);
        glColor3ub(0,0,0);
        glVertex2f(-10.18f + dx, -18.24f);
        glVertex2f(-9.76f + dx, -17.53f);
        glEnd();
    }

    // Calculate the start and end x positions for the rails
    float railStartX = -10.6f; // Slightly before the first tie
    float railEndX = railStartX + (numSegments - 1) * xOffset + 1.2f + (numSegments * xOffset); // Extend rails

    // Y positions for the two rails (adjust as needed for your drawing)
    float leftRailY1 = -18.00f; // Top edge of left rail
    float leftRailY2 = -18.18f; // Bottom edge of left rail

    float rightRailY1 = -17.48f; // Top edge of right rail
    float rightRailY2 = -17.56f; // Bottom edge of right rail

    // LEFT RAIL (grey)
    glColor3ub(112, 107, 108);
    glBegin(GL_POLYGON);
    glVertex2f(railStartX, leftRailY1);
    glVertex2f(railEndX,    leftRailY1);
    glVertex2f(railEndX,    leftRailY2);
    glVertex2f(railStartX, leftRailY2);
    glEnd();

    // LEFT RAIL OUTLINE (black)
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glColor3ub(0, 0, 0);
    glVertex2f(railStartX, leftRailY1);
    glVertex2f(railEndX,    leftRailY1);
    glVertex2f(railEndX,    leftRailY2);
    glVertex2f(railStartX, leftRailY2);
    glEnd();

    // RIGHT RAIL (grey)
    glColor3ub(112, 107, 108);
    glBegin(GL_POLYGON);
    glVertex2f(railStartX, rightRailY1);
    glVertex2f(railEndX,    rightRailY1);
    glVertex2f(railEndX,    rightRailY2);
    glVertex2f(railStartX, rightRailY2);
    glEnd();

    // RIGHT RAIL OUTLINE (black)
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glColor3ub(0, 0, 0);
    glVertex2f(railStartX, rightRailY1);
    glVertex2f(railEndX,    rightRailY1);
    glVertex2f(railEndX,    rightRailY2);
    glVertex2f(railStartX, rightRailY2);
    glEnd();

    glPopMatrix();
}

//sId6.1
void scircle(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();

    glTranslatef(x, y, z);
    glScalef(1.9f, 1.9f, 1.0f);

   //wheel whole - medium cool gray
	glBegin(GL_POLYGON);
	for(int i=0;i<200;i++)
        {
            glColor3ub(130, 138, 140);
            float pi=3.1416;
            float A=(i*2*pi)/200;
            float r=0.2;
            float x = r * cos(A);
            float y = r * sin(A);
            glVertex2f(x,y );
        }
    glEnd();

    // wheel inner - medium-dark gray
    glBegin(GL_POLYGON);
	for(int i=0;i<200;i++)
        {
            glColor3ub(90, 92, 97);
            float pi=3.1416;
            float A=(i*2*pi)/200;
            float r=0.15;
            float x = r * cos(A);
            float y = r * sin(A);
            glVertex2f(x,y );
        }
    glEnd();

    //wheel inner - medium cool gray
	glBegin(GL_POLYGON);
	for(int i=0;i<200;i++)
        {
            glColor3ub(130, 138, 140);
            float pi=3.1416;
            float A=(i*2*pi)/200;
            float r=0.05;
            float x = r * cos(A);
            float y = r * sin(A);
            glVertex2f(x,y );
        }
    glEnd();


        glPopMatrix();
}

//sId4.1
void sMilWindow(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();

    glTranslatef(x, y, z);
    glScalef(2.0f, 2.0f, 1.0f);

   //wheel whole - medium cool gray
	glBegin(GL_POLYGON);
	for(int i=0;i<200;i++)
        {
            glColor3ub(130, 138, 140);
            float pi=3.1416;
            float A=(i*2*pi)/200;
            float r=0.2;
            float x = r * cos(A);
            float y = r * sin(A);
            glVertex2f(x,y );
        }
    glEnd();

    // wheel inner - medium-dark gray
    glBegin(GL_POLYGON);
	for(int i=0;i<200;i++)
        {
            glColor3ub(90, 92, 97);
            float pi=3.1416;
            float A=(i*2*pi)/200;
            float r=0.13;
            float x = r * cos(A);
            float y = r * sin(A);
            glVertex2f(x,y );
        }
    glEnd();



        glPopMatrix();
}

//sId4.1
void sTrainWindow(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    //glScalef(17.0f, 17.0f, 1.0f);

    //whole body - off-black
glBegin(GL_POLYGON);
glColor3ub(44, 48, 51); // Base color passed as argument
glVertex2f(-11.26f, -13.55f); // L2
glVertex2f(-9.67f, -13.55f);  // O2
glVertex2f(-9.68f, -14.28f);  // N2
glVertex2f(-11.26f, -14.29f); // M2
glEnd();

// window shades - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-11.26f, -14.05f); // P2
glVertex2f(-10.82f, -13.55f); // S2
glVertex2f(-10.69f, -13.55f); // R2
glVertex2f(-11.26f, -14.16f); // Q2
glEnd();

// window shades - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-10.25f, -13.55f); // U2
glVertex2f(-10.04f, -13.55f); // V2
glVertex2f(-10.54f, -14.29f); // W2
glVertex2f(-10.86f, -14.29f); // T2
glEnd();

// window shades - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-10.2f, -14.29f);  // Z2
glVertex2f(-9.98f, -14.29f);  // A3
glVertex2f(-9.68f, -13.9f);   // B3
glVertex2f(-9.68f, -13.78f);  // C3
glEnd();


        glPopMatrix();
}

//sId1.3
void sTrainWindowLittle(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(0.55f, 0.55f, 1.0f);


    //whole body - off-black
glBegin(GL_POLYGON);
glColor3ub(44, 48, 51); // Base color passed as argument
glVertex2f(-11.28f, -13.55f); // L2
glVertex2f(-9.67f, -13.53f);  // O2
glVertex2f(-9.68f, -14.28f);  // N2
glVertex2f(-11.26f, -14.29f); // M2
glEnd();

// window shades - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-11.28f, -14.05f); // P2
glVertex2f(-10.82f, -13.53f); // S2
glVertex2f(-10.69f, -13.54f); // R2
glVertex2f(-11.27f, -14.16f); // Q2
glEnd();

// window shades - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-10.25f, -13.53f); // U2
glVertex2f(-10.04f, -13.53f); // V2
glVertex2f(-10.54f, -14.29f); // W2
glVertex2f(-10.86f, -14.29f); // T2
glEnd();

// window shades - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-10.2f, -14.29f);  // Z2
glVertex2f(-9.98f, -14.29f);  // A3
glVertex2f(-9.68f, -13.9f);   // B3
glVertex2f(-9.68f, -13.78f);  // C3
glEnd();


        glPopMatrix();
}

//sId1.4
void sTrainDoor(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(0.68f, 1.0f, 1.0f);

//2ND DOOR Body - light, desaturated blue-gray

glBegin(GL_POLYGON);
glColor3ub(204, 204, 214); // Base color passed as argument
glVertex2f(-5.74f, -14.91f); // U3
glVertex2f(-4.4f, -14.91f);  // V3
glVertex2f(-4.35f, -16.92f); // Z3
glVertex2f(-5.73f, -16.94f); // W3
glEnd();

//2ND DOOR Body outline- dark, muted gray with a very subtle hint of purple or brown

glLineWidth(3);
glBegin(GL_LINE_LOOP);
glColor3ub(69, 69, 76); // Base color passed as argument
glVertex2f(-5.74f, -14.91f); // U3
glVertex2f(-4.35f, -14.91f);  // V3
glVertex2f(-4.35f, -16.92f); // Z3
glVertex2f(-5.73f, -16.92f); // W3
glEnd();

//2ND DOOR MIDDLE - dark, muted gray with a very subtle hint of purple or brown
glLineWidth(3);
glBegin(GL_LINES);
glColor3ub(69, 69, 76);// Base color passed as argument
glVertex2f(-5.0352,-14.90373);  // Q3
glVertex2f(-5.04115,-16.92493);  // R3

glEnd();

//Door window - dark charcoal gray
glBegin(GL_POLYGON);
glColor3ub(51, 56, 61); // Base color passed as argument
glVertex2f(-5.53f, -15.09f);  // C4
glVertex2f(-5.24f, -15.09f); // D4
glVertex2f(-5.24f, -15.99f); // F4
glVertex2f(-5.53f, -15.99f); // E4
glEnd();

//Door window - dark charcoal gray
glBegin(GL_POLYGON);
glColor3ub(51, 56, 61);// Base color passed as argument
glVertex2f(-4.88f, -15.09f); // G4
glVertex2f(-4.61f, -15.09f);   // H4
glVertex2f(-4.61f, -15.99f); // J4
glVertex2f(-4.88f, -15.99f); // I4
glEnd();
        glPopMatrix();
}

//sId1.5
void sCompartment(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    //glScalef(17.0f, 17.0f, 1.0f);

    //holding together piece in the middle of two compartment
    glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-3.76f, -13.66f);  // S1
glVertex2f(-3.52f, -13.69f);  // T4
glVertex2f(-3.5f, -16.95f);   // Z4
glVertex2f(-3.75f, -16.96f);  // N1
glEnd();
//second compartment wheels
    scircle(-2.5,-17.7,0);
    scircle(-1.7,-17.7,0);
    scircle(-0.9,-17.7,0);
    scircle(-0.1,-17.7,0);

    scircle(6.5,-17.7,0);
    scircle(7.3,-17.7,0);
    scircle(8.1,-17.7,0);
    scircle(8.9,-17.7,0);
//Second compartment - bodyv - red
glBegin(GL_POLYGON);
glColor3ub(204, 82, 71);  // Base color passed as argument
glVertex2f(-3.52f, -13.18f); // S4
glVertex2f(-3.5f, -17.47f);  // B5
glVertex2f(9.66f, -17.41f);  // C5
glVertex2f(9.66f, -13.14f);  // K5
glEnd();

//Second compartment upper part - salmon red
glBegin(GL_POLYGON);
glColor3ub(220, 110, 99); // Base color passed as argument
glVertex2f(-3.52f, -13.18f); // S4
glVertex2f(-3.52f, -13.69f); // T4
glVertex2f(9.67f, -13.62f);  // J5
glVertex2f(9.66f, -13.14f);  // K5
glEnd();

//Second compartment grey streak body - medium gray with a slight blue tint
glBegin(GL_POLYGON);
glColor3ub(128, 138, 140);// Base color passed as argument
glVertex2f(9.66437,-14.51572);  // I5
glVertex2f(9.66f, -15.17f);  // F5
glVertex2f(-3.49f, -15.21f); // L5
glVertex2f(-3.51f, -14.57f); // U4
glEnd();

//Second compartment grey streak middle - lavender gray
glBegin(GL_POLYGON);
glColor3ub(204, 204, 214); // Base color passed as argument
glVertex2f(-3.51f, -14.66f); // V4
glVertex2f(-3.5f, -14.77f);  // W4
glVertex2f(9.67f, -14.69f);  // G5
glVertex2f(9.66f, -14.59f);  // H5
glEnd();

//Second compartment second lowest part - brick red
glBegin(GL_POLYGON);
glColor3ub(178, 69, 69); //  brick red
glVertex2f(9.68f, -16.91f);  // E5
glVertex2f(9.68f, -17.19f);  // D5
glVertex2f(-3.5f, -17.24f);  // A5
glVertex2f(-3.5f, -16.95f);  // Z4
glEnd();

//Second compartment lowest part - gray
glBegin(GL_POLYGON);
glColor3ub(51, 51, 51); // Base color passed as argument
glVertex2f(9.68f, -17.19f);  // D5
glVertex2f(9.66f, -17.41f);  // C5
glVertex2f(-3.5f, -17.47f);  // B5
glVertex2f(-3.5f, -17.24f);  // A5
glEnd();

//Second compartment doors
sTrainDoor(1,0,0);
sTrainDoor(12.3,0,0);

//Second compartment windows upper
sTrainWindow(9.5,0,0);
sTrainWindow(11.5,0,0);
sTrainWindow(13.5,0,0);
sTrainWindow(15.5,0,0);
sTrainWindow(17.5,0,0);

//Second compartment windows lower
sTrainWindowLittle(4.4,-8.5,0);
sTrainWindowLittle(5.4,-8.5,0);
sTrainWindow(11.5,-2,0);
sTrainWindow(13.5,-2,0);
sTrainWindow(15.5,-2,0);
sTrainWindowLittle(12.3,-8.5,0);
sTrainWindowLittle(13.3,-8.5,0);


        glPopMatrix();
}

//sId1
void sWholeTrain(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move, 0.0f, 0.0f);
    glTranslatef(x, y, z);
    //glScalef(17.0f, 17.0f, 1.0f);

    scircle(-15.8,-17.7,0);
    scircle(-15.0,-17.7,0);
    scircle(-14.2,-17.7,0);
    scircle(-13.4,-17.7,0);

    scircle(-4.5,-17.7,0);
    scircle(-5.3,-17.7,0);
    scircle(-6.1,-17.7,0);
    scircle(-6.9,-17.7,0);


    // Train body - red
glBegin(GL_POLYGON);
glColor3ub(204, 82, 71); // Base color passed as argument
glVertex2f(-16.92f, -17.53f); // F1
glVertex2f(-16.89f, -17.31f); // G1
glVertex2f(-16.91f, -17.01f); // H1
glVertex2f(-16.47f, -15.82f); // I1
glVertex2f(-15.19f, -14.39f); // J1
glVertex2f(-13.41f, -13.24f); // K1
glVertex2f(-3.76f, -13.21f);  // L1
glVertex2f(-3.74f, -17.5f);   // M1
glEnd();

//Lowest part grey
glBegin(GL_POLYGON);
glColor3ub(51, 51, 51); // Base color passed as argument
glVertex2f(-16.89f, -17.53f); // F1
glVertex2f(-16.89f, -17.31f); // G1
glVertex2f(-3.74f, -17.25f);  // O1
glVertex2f(-3.74f, -17.5f);   // M1
glEnd();

//2nd lowest part - brick red
glBegin(GL_POLYGON);
glColor3ub(178, 69, 69); // Base color passed as argument
glVertex2f(-3.74f, -17.25f);  // O1
glVertex2f(-3.75f, -16.96f);  // N1
glVertex2f(-16.91f, -17.01f); // H1
glVertex2f(-16.89f, -17.31f); // G1
glEnd();

//train front window body - off-black
glBegin(GL_POLYGON);
glColor3ub(44, 48, 51); // Base color passed as argument
glVertex2f(-15.19f, -14.39f); // J1
glVertex2f(-14.03f, -14.42f); // P1
glVertex2f(-14.03f, -15.81f); // Q1
glVertex2f(-16.47f, -15.81f); // I1
glEnd();

//train front window shade - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-15.06f, -14.38f); // T1
glVertex2f(-14.77f, -14.39f); // U1
glVertex2f(-15.8f, -15.8f);   // W1
glVertex2f(-16.33f, -15.78f); // V1
glEnd();

//train front window shade - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-14.33f, -14.4f); // Z1
glVertex2f(-14.12f, -14.4f); // A2
glVertex2f(-14.93f, -15.77f); // C2
glVertex2f(-15.34f, -15.78f); // B2
glEnd();

// train upper shade - salmon pink
glBegin(GL_POLYGON);
glColor3ub(220, 110, 99); // Base color passed as argument
glVertex2f(-13.41f, -13.24f); // K1
glVertex2f(-3.76f, -13.21f);  // L1
glVertex2f(-3.74f, -13.66f);  // S1
glVertex2f(-14.04f, -13.69f); // R1
glEnd();

//grey streak in front - medium gray with a slight blue tint
glBegin(GL_POLYGON);
glColor3ub(128, 138, 140);// Base color passed as argument
glVertex2f(-11.7f, -15.22f);   // D2
glVertex2f(-10.86f, -14.59f);  // E2
glVertex2f(-3.75f, -14.54f);   // F2
glVertex2f(-3.74f, -15.2f);    // G2
glEnd();

//middle light grey streak in front - lavender gray
glBegin(GL_POLYGON);
glColor3ub(204, 204, 214); // Base color passed as argument
glVertex2f(-3.75f, -14.64f);   // H2
glVertex2f(-3.75f, -14.73f);   // I2
glVertex2f(-11.1f, -14.76f);   // J2
glVertex2f(-10.97f, -14.66f);  // K2
glEnd();

//Windows
sTrainWindow(0.3,0.0,0);
sTrainWindow(2.3,0.0,0);
sTrainWindow(4.3,0.0,0);
sTrainWindow(2.3,-2.0,0);
sTrainWindow(0.3,-2.0,0);
sTrainWindowLittle(-0.0,-8.5,0);
sTrainWindowLittle(-1.0,-8.5,0);


//  front door body - salmon pink
glBegin(GL_POLYGON);
glColor3ub(220, 110, 99); // Base color passed as argument
glVertex2f(-13.33f, -14.95f); // E3
glVertex2f(-12.37f, -14.93f); // F3
glVertex2f(-12.36f, -16.78f); // G3
glVertex2f(-13.31f, -16.77f); // H3
glEnd();

//  front door body outline - reddish-brown
glLineWidth(2);
glBegin(GL_LINE_LOOP);
glColor3ub(154, 77, 69); // Base color passed as argument
glVertex2f(-13.33f, -14.95f); // E3
glVertex2f(-12.37f, -14.95f); // F3
glVertex2f(-12.37f, -16.78f); // G3
glVertex2f(-13.33f, -16.78f); // H3
glEnd();


//  front door glass - off black
glBegin(GL_POLYGON);
glColor3ub(44, 48, 51); // Base color passed as argument
glVertex2f(-13.16f, -15.05f); // I3
glVertex2f(-12.52f, -15.04f); // J3
glVertex2f(-12.52f, -15.95f); // L3
glVertex2f(-13.17f, -15.96f); // K3
glEnd();

// front door glass shade - slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-12.91f, -15.05f); // M3
glVertex2f(-12.77f, -15.05f); // N3
glVertex2f(-13.17f, -15.51f); // P3
glVertex2f(-13.17f, -15.51f); // O3
glEnd();

//  front door glass shade - slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-12.52f, -15.1f);  // Q3
glVertex2f(-12.52f, -15.37f);  // R3
glVertex2f(-12.75f, -15.95f); // T3
glVertex2f(-12.93f, -15.95f); // S3
glEnd();


sTrainDoor(-1.0,0.0,0);


sCompartment(0,0,0);
sCompartment(13.4,0,0);
sCompartment(26.8,0,0);
sCompartment(40.2,0,0);
sCompartment(53.6,0,0);

    glPopMatrix();
}

//sId2
void sRailTrack(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    //glScalef(22.0f, 22.0f, 1.0f);
// Draw mud/stone background under the rail track
glBegin(GL_POLYGON);
// Muddy brown: glColor3ub(139, 115, 85);
// Stone gray:  glColor3ub(120, 120, 120);
glColor3ub(139, 115, 85); // Mud color
glVertex2f(-12.0f, -19.0f); // left-bottom
glVertex2f(60.0f, -19.0f);  // right-bottom
glVertex2f(60.0f, -16.8f);  // right-top
glVertex2f(-12.0f, -16.8f); // left-top
glEnd();
int numSegments = 42; // Number of rail ties
float xOffset = 1.0f; // Distance between each tie

for (int i = 0; i < numSegments; ++i) {
    float dx = i * xOffset; // Offset for this segment

    // Brown part front - russet
    glBegin(GL_POLYGON);
    glColor3ub(126, 80, 55);
    glVertex2f(-10.3f + dx, -18.28f);   // R5
    glVertex2f(-10.1f + dx, -18.28f);   // S5
    glVertex2f(-10.09f + dx, -18.35f);  // U5
    glVertex2f(-10.3f + dx, -18.35f);   // T5
    glEnd();

    // Brown part front outline - black
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glColor3ub(0, 0, 0);
    glVertex2f(-10.3f + dx, -18.28f);   // R5
    glVertex2f(-10.1f + dx, -18.28f);   // S5
    glVertex2f(-10.09f + dx, -18.35f);  // U5
    glVertex2f(-10.3f + dx, -18.35f);   // T5
    glEnd();

    // Brown part upper - russet
    glBegin(GL_POLYGON);
    glColor3ub(126, 80, 55);
    glVertex2f(-10.3f + dx, -18.28f);   // R5
    glVertex2f(-9.83f + dx, -17.48f);   // V5
    glVertex2f(-9.66f + dx, -17.48f);   // W5
    glVertex2f(-10.1f + dx, -18.28f);   // S5
    glEnd();

    // Brown part upper outline - black
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glColor3ub(0, 0, 0);
    glVertex2f(-10.3f + dx, -18.28f);   // R5
    glVertex2f(-9.83f + dx, -17.48f);   // V5
    glVertex2f(-9.66f + dx, -17.48f);   // W5
    glVertex2f(-10.1f + dx, -18.28f);   // S5
    glEnd();

    // Brown part side - russet
    glBegin(GL_POLYGON);
    glColor3ub(126, 80, 55);
    glVertex2f(-10.1f + dx, -18.28f);   // S5
    glVertex2f(-10.09f + dx, -18.35f);  // U5
    glVertex2f(-9.64f + dx, -17.56f);   // Z5
    glVertex2f(-9.66f + dx, -17.48f);   // W5
    glEnd();

    // Brown part side outline - black
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glColor3ub(0, 0, 0);
    glVertex2f(-10.1f + dx, -18.28f);   // S5
    glVertex2f(-10.09f + dx, -18.35f);  // U5
    glVertex2f(-9.64f + dx, -17.56f);   // Z5
    glVertex2f(-9.66f + dx, -17.48f);   // W5
    glEnd();

    // Black points on two part
    glPointSize(4);
    glBegin(GL_POINTS);
    glColor3ub(0,0,0);
    glVertex2f(-10.18f + dx, -18.24f);  // E6
    glVertex2f(-9.76f + dx, -17.53f);   // D6
    glEnd();
}

// Calculate the start and end x positions for the rails
float railStartX = -10.6f; // Slightly before the first tie
float railEndX   = railStartX + (numSegments - 1) * xOffset + 1.2f; // Slightly after the last tie

// Y positions for the two rails (adjust as needed for your drawing)
float leftRailY1 = -18.00f; // Top edge of left rail
float leftRailY2 = -18.18f; // Bottom edge of left rail

float rightRailY1 = -17.48f; // Top edge of right rail
float rightRailY2 = -17.56f; // Bottom edge of right rail

// LEFT RAIL (grey)
glBegin(GL_POLYGON);
glColor3ub(112, 107, 108);
glVertex2f(railStartX, leftRailY1);
glVertex2f(railEndX,   leftRailY1);
glVertex2f(railEndX,   leftRailY2);
glVertex2f(railStartX, leftRailY2);
glEnd();

// LEFT RAIL OUTLINE (black)
glLineWidth(2);
glBegin(GL_LINE_LOOP);
glColor3ub(0, 0, 0);
glVertex2f(railStartX, leftRailY1);
glVertex2f(railEndX,   leftRailY1);
glVertex2f(railEndX,   leftRailY2);
glVertex2f(railStartX, leftRailY2);
glEnd();

// RIGHT RAIL (grey)
glBegin(GL_POLYGON);
glColor3ub(112, 107, 108);
glVertex2f(railStartX, rightRailY1);
glVertex2f(railEndX,   rightRailY1);
glVertex2f(railEndX,   rightRailY2);
glVertex2f(railStartX, rightRailY2);
glEnd();

// RIGHT RAIL OUTLINE (black)
glLineWidth(2);
glBegin(GL_LINE_LOOP);
glColor3ub(0, 0, 0);
glVertex2f(railStartX, rightRailY1);
glVertex2f(railEndX,   rightRailY1);
glVertex2f(railEndX,   rightRailY2);
glVertex2f(railStartX, rightRailY2);
glEnd();


        glPopMatrix();
}

//sId3.1
void sHouseWindow(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(1.2f, 1.2f, 1.0f);

//Window lower part whitish
glBegin(GL_POLYGON);
glColor3ub(255, 240, 230); // Seashell
glVertex2f(14.31f, -8.11f);   // M4
glVertex2f(14.94f, -8.11f);   // L4
glVertex2f(14.96f, -8.15f);   // O4
glVertex2f(14.29f, -8.15f);   // N4
glEnd();

//Window inner - blue
glBegin(GL_POLYGON);
glColor3ub(135, 206, 250); // Light Sky Blue
glVertex2f(14.32f, -7.34f);   // Q5
glVertex2f(14.94f, -7.34f);    // J6
glVertex2f(14.94f, -8.0f);     // K6
glVertex2f(14.31f, -8.0f);    // L6
glEnd();

    //Outer layer window
glLineWidth(2);
glBegin(GL_LINE_LOOP);
glColor3ub(101, 71, 38); // Walnut
glVertex2f(14.32f, -7.28f);   // N
glVertex2f(14.94f, -7.28f);   // K4
glVertex2f(14.94f, -8.03f);   // L4
glVertex2f(14.31f, -8.03f);   // M4
glEnd();

//window x,y axis
glBegin(GL_LINES);
glColor3ub(101, 71, 38); // Walnut
glVertex2f(14.63f, -7.29f);   // P4
glVertex2f(14.63f, -8.02f);   // Q4
glVertex2f(14.35f, -7.68f);   // R4
glVertex2f(14.91f, -7.68f);   // P5

glEnd();


        glPopMatrix();
}


void addDrop() {
    if (totalDrops < MAX_DROPS) {
        dropX[totalDrops] = -20.0f + static_cast<float>(rand()) / (RAND_MAX / 40.0f); // -20 to 20
        dropY[totalDrops] = 20.0f;
        totalDrops++;
    }
}

//ANIM5
void updateRain() {
    if (isRaining) {
        for (int i = 0; i < totalDrops; i++) {
            dropY[i] -= 0.5f; // speed
            // If raindrop hits the ground (rail track area)
            if (dropY[i] <= waterLevel + 1.2f) {
                // Remove the drop by shifting others down
                for (int j = i; j < totalDrops - 1; j++) {
                    dropX[j] = dropX[j + 1];
                    dropY[j] = dropY[j + 1];
                }
                totalDrops--;
                i--;
            }
        }
        // Add a few new drops
        for (int i = 0; i < 10; i++) addDrop();
    }

}

//sId8 - ANIM6
void drawRaindrops() {
    if (!isRaining) return;
    glColor3f(0.6f, 0.8f, 1.0f); // Light blue
    glBegin(GL_LINES);
    for (int i = 0; i < totalDrops; i++) {
        glVertex2f(dropX[i], dropY[i]);
        glVertex2f(dropX[i], dropY[i] - 1.0f);
    }
    glEnd();
}

//sId9 - ANIM7
void drawPuddles() {
    if (!isRaining && hasRained) {
        glColor4f(0.6f, 0.8f, 1.0f, 0.7f); // light blue, semi-transparent
        // Place puddles higher (e.g., y = -13.5) and skip the leftmost one
        for (float x = -10.0f; x < 20.0f; x += 6.0f) { // Start at -10.0f, not -16.0f
            glBegin(GL_POLYGON);
            for (int i = 0; i < 32; ++i) {
                float theta = 2.0f * 3.1416f * i / 32;
                float px = x + 1.2f * cosf(theta);
                float py = -12.0f + 0.3f * sinf(theta); // y = -13.5 is higher up
                glVertex2f(px, py);
            }
            glEnd();
        }
    }
}


void updateRainTimer(int value) {
    updateRain();
    glutPostRedisplay();
    glutTimerFunc(20, updateRainTimer, 0);
}

//sId3
void sHouse(float x, float y, float z,float sx, float sy, float sz) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx,sy,sz);

//House slate right
glBegin(GL_POLYGON);
glColor3ub(108, 17, 17); // Maroon
glVertex2f(11.83f, -4.58f);   // B7
glVertex2f(16.44f, -4.46f);   // D7
glVertex2f(18.04,-6.93574);   // E7
glVertex2f(14.00f, -6.99f);   // C7
glEnd();

//House slate right
glBegin(GL_POLYGON);
glColor3ub(108, 17, 17); // Maroon
glVertex2f(11.83f, -4.58f);   // B7
glVertex2f(16.44f, -4.46f);   // D7
glVertex2f(18.37f, -6.95f);   // F7
glVertex2f(14.04f, -6.89f);   // C7
glEnd();


// Polygon vertices
float B7x = 11.83f, B7y = -4.58f;
float D7x = 16.44f, D7y = -4.46f;
float F7x = 18.37f, F7y = -6.95f;
float C7x = 14.04f, C7y = -6.89f;

// Parameters
int numLines = 7; // Number of horizontal lines
float topOffset = 0.1f;    // How far below the top edge to start
float bottomOffset = 0.1f; // How far above the bottom edge to end

// Calculate y range
float yTop = (B7y + D7y) / 2.0f - topOffset;
float yBottom = (F7y + C7y) / 2.0f + bottomOffset;

// Draw horizontal lines
for (int i = 0; i < numLines; ++i) {
    float t = (float)i / (numLines - 1); // 0 to 1
    float y = yTop + t * (yBottom - yTop);

    // Interpolate x on left edge (B7 to C7)
    float xLeft = B7x + (C7x - B7x) * ((y - B7y) / (C7y - B7y));
    // Interpolate x on right edge (D7 to F7)
    float xRight = D7x + (F7x - D7x) * ((y - D7y) / (F7y - D7y));

    glBegin(GL_LINES);
    glColor3ub(143, 49, 49); // Barn Red
    glVertex2f(xLeft, y);
    glVertex2f(xRight, y);
    glEnd();
}

//House slate right outline
glLineWidth(4);
glBegin(GL_LINE_LOOP);
glColor3ub(108, 17, 17); // Maroon
glVertex2f(11.83f, -4.58f);   // B7
glVertex2f(16.44f, -4.46f);   // D7
glVertex2f(18.37f, -6.95f);   // F7
glVertex2f(14.04f, -6.89f);   // C7
glEnd();

// B7C7
glLineWidth(10);
glBegin(GL_LINES);
glColor3ub(180, 63, 49); // Fire Brick
glVertex2f(11.83f, -4.58f);   // B7
glVertex2f(14.04f, -6.89f);   // C7
glEnd();

// B7A7
glLineWidth(14);
glBegin(GL_LINES);
glColor3ub(180, 63, 49); // Fire Brick
glVertex2f(11.83f, -4.58f);   // B7
glVertex2f(9.58f, -6.94f);    // A7
glEnd();

// hOUSE LEFT
glBegin(GL_POLYGON);
glColor3ub(255, 238, 203); // Blanched Almond
glVertex2f(9.78f, -7.07f);    // T6
glVertex2f(11.83f, -4.94f);   // U6
glVertex2f(13.84f, -7.03f);   // V6
glVertex2f(13.84f, -10.0f);   // Z6
glVertex2f(9.82f, -9.97f);    // W6
glEnd();




// hOUSE right
glBegin(GL_POLYGON);
glColor3ub(255, 218, 170); // Navajo White
glVertex2f(13.84f, -7.03f);   // V6
glVertex2f(18.37f, -6.95f);   // F7
glVertex2f(18.38f, -9.96f);   // G7
glVertex2f(13.84f, -10.0f);   // Z6
glEnd();


//Door outer outer
glBegin(GL_POLYGON);
glColor3ub(255, 255, 204); // Light Yellow
glVertex2f(10.44f, -8.01f);   // K7
glVertex2f(11.81f, -6.52f);   // J7
glVertex2f(13.29f, -8.05f);   // N7
glVertex2f(13.33f, -9.98f);   // M7
glVertex2f(10.44f, -9.98f);   // L7
glEnd();

// Door outer
glBegin(GL_POLYGON);
glColor3ub(255, 217, 171); // Navajo White
glVertex2f(10.75f, -8.23f);   // O7
glVertex2f(12.91f, -8.17f);   // P7
glVertex2f(12.94f, -9.98f);   // R7
glVertex2f(10.73f, -9.99f);   // Q7
glEnd();

// Door outer outline
glLineWidth(3);
glBegin(GL_LINE_LOOP);
glColor3ub(196, 141, 107); // Tumbleweed
glVertex2f(10.75f, -8.23f);   // O7
glVertex2f(12.91f, -8.17f);   // P7
glVertex2f(12.94f, -9.98f);   // R7
glVertex2f(10.73f, -9.99f);   // Q7
glEnd();

//Door outer shade right
glLineWidth(6);
glBegin(GL_LINES);
glColor3ub(255, 217, 171); // Navajo White
glVertex2f(13.33f, -9.98f);   // M7
glVertex2f(13.29f, -8.05f);   // N7
glEnd();

//maindoor
glBegin(GL_POLYGON);
glColor3ub(132, 94, 50); // Golden Brown
glVertex2f(11.31f, -8.57f);   // V7
glVertex2f(12.35f, -8.56f);   // U7
glVertex2f(12.33f, -9.97f);   // T7
glVertex2f(11.33f, -9.98f);   // S7
glEnd();

//maindoor outline
glLineWidth(2);
glBegin(GL_LINE_LOOP);
glColor3ub(69, 50, 20); // Dark Walnut
glVertex2f(11.31f, -8.57f);   // V7
glVertex2f(12.35f, -8.56f);   // U7
glVertex2f(12.33f, -9.97f);   // T7
glVertex2f(11.33f, -9.98f);   // S7
glEnd();

//maindoor inner - 1
glBegin(GL_POLYGON);
glColor3ub(158, 112, 65); // Sienna
glVertex2f(11.55f, -8.76f);   // W7
glVertex2f(12.13f, -8.76f);   // B8
glVertex2f(12.12f, -9.06f);   // A8
glVertex2f(11.55f, -9.05f);   // Z7
glEnd();

//maindoor inner - 2
glBegin(GL_POLYGON);
glColor3ub(158, 112, 65); // Sienna
glVertex2f(11.55f, -9.2f);   // W7
glVertex2f(12.13f, -9.2f);   // B8
glVertex2f(12.12f, -9.5f);   // A8
glVertex2f(11.55f, -9.5f);   // Z7
glEnd();

//maindoor inner - 3
glBegin(GL_POLYGON);
glColor3ub(158, 112, 65); // Sienna
glVertex2f(11.55f, -9.64f);   // W7
glVertex2f(12.13f, -9.64f);   // B8
glVertex2f(12.12f, -9.94f);   // A8
glVertex2f(11.55f, -9.94f);   // Z7
glEnd();


glPointSize(4);
glColor3ub(0,0,0); // black

glBegin(GL_POINTS);
glVertex2f(11.41f, -9.35f);   // C8
glEnd();


// wINDOWS - 6
sHouseWindow(-2.8,1.5,0);
sHouseWindow(-1.4,1.5,0);
sHouseWindow(0,1.5,0);

sHouseWindow(-2.8,0.15,0);
sHouseWindow(-1.4,0.15,0);
sHouseWindow(0,0.15,0);



// H7I7
glBegin(GL_LINES);
glColor3ub(255, 218, 170); // Navajo White
glVertex2f(11.76f, -6.15f);   // N6
glVertex2f(13.65f, -7.91f);   // I7
glEnd();

// R6S6
glLineWidth(8);
glBegin(GL_LINES);
glColor3ub(99, 13, 11); // Dark Maroon
glVertex2f(11.77765,-6.38983);    // R6
glVertex2f(10.22088,-8.05563);   // S6
glEnd();

// R6Q6
glLineWidth(6);
glBegin(GL_LINES);
glColor3ub(99, 13, 11); // Dark Maroon
glVertex2f(11.80f, -6.41f);    // R6
glVertex2f(13.41f, -8.13f);   // Q6
glEnd();

// N6M6
glBegin(GL_LINES);
glColor3ub(205, 92, 92); // Indian Red
glVertex2f(11.76f, -6.15f);   // N6
glVertex2f(10.0f, -8.0f);     // M6
glEnd();



//chimney-LOWER
glBegin(GL_POLYGON);
glColor3ub(255, 217, 171); // Navajo White
glVertex2f(12.4f, -3.91f);   // E8
glVertex2f(13.24f, -3.91f);  // F8
glVertex2f(13.24f, -4.48f);  // G8
glVertex2f(12.4f, -4.48f);   // D8
glEnd();

//chimney -  UPPER
glBegin(GL_POLYGON);
glColor3ub(225, 142, 98); // Sandy Brown
glVertex2f(12.33f, -3.75f);   // I8
glVertex2f(13.31f, -3.74f);   // J8
glVertex2f(13.32f, -3.9f);    // K8
glVertex2f(12.33f, -3.89f);   // H8
glEnd();



// U6T6
glLineWidth(8);
glBegin(GL_LINES);
glColor3ub(255, 218, 170); // Navajo White
glVertex2f(11.83f, -4.94f);   // U6
glVertex2f(9.78f, -7.07f);    // T6
glEnd();

// U6V6
glBegin(GL_LINES);
glColor3ub(255, 218, 170); // Navajo White
glVertex2f(11.83f, -4.94f);   // U6
glVertex2f(13.84f, -7.03f);   // V6
glEnd();

// O6P6
glLineWidth(6);
glBegin(GL_LINES);
glColor3ub(181, 62, 46); // Fire Brick
glVertex2f(11.76f, -6.15f);   // N6
glVertex2f(13.51f, -7.97f);   // P6
glEnd();

        glPopMatrix();
}

//sId4.2
void sWindmillblade(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(_angle1, 0.0f, 0.0f, 1.0f);

    float blade[6][2] = {
        {0.69f - 0.44f, 3.31f - 0.78f},
        {1.39f - 0.44f, 3.16f - 0.78f},
        {1.5f  - 0.44f, 2.94f - 0.78f},
        {0.67f - 0.44f, 0.85f - 0.78f},
        {0.48f - 0.44f, 0.7f  - 0.78f},
        {0.16f - 0.44f, 0.8f  - 0.78f}
    };
    int numBlades = 6;
    float scale = 0.8f;

    for (int b = 0; b < numBlades; ++b) {
        float angle = 2 * PI * b / numBlades;

        // Filled blade
        glBegin(GL_POLYGON);
        glColor3ub(147, 122, 115);  // Rose Taupe
        for (int i = 0; i < 6; ++i) {
            float dx = blade[i][0] * scale;
            float dy = blade[i][1] * scale;
            float xr = dx * cos(angle) - dy * sin(angle);
            float yr = dx * sin(angle) + dy * cos(angle);
            glVertex2f(xr, yr);
        }
        glEnd();

        // Outline
        glLineWidth(2.0f);
        glColor3ub(80, 40, 20); // Dark brown
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 6; ++i) {
            float dx = blade[i][0] * scale;
            float dy = blade[i][1] * scale;
            float xr = dx * cos(angle) - dy * sin(angle);
            float yr = dx * sin(angle) + dy * cos(angle);
            glVertex2f(xr, yr);
        }
        glEnd();

        // Horizontal lines across the blade
        int numLines = 18; // Number of horizontal lines
        for (int l = 1; l < numLines; ++l) {
            float t = (float)l / numLines;
            // Interpolate between top and bottom edges
            float xStart = blade[0][0] * (1 - t) + blade[3][0] * t;
            float yStart = blade[0][1] * (1 - t) + blade[3][1] * t;
            float xEnd   = blade[1][0] * (1 - t) + blade[4][0] * t;
            float yEnd   = blade[1][1] * (1 - t) + blade[4][1] * t;

            // Apply scale and rotation
            float xs = xStart * scale;
            float ys = yStart * scale;
            float xe = xEnd * scale;
            float ye = yEnd * scale;

            float xrs = xs * cos(angle) - ys * sin(angle);
            float yrs = xs * sin(angle) + ys * cos(angle);
            float xre = xe * cos(angle) - ye * sin(angle);
            float yre = xe * sin(angle) + ye * cos(angle);

            glLineWidth(1.5f);
            glColor3ub(100, 80, 75);  // Darker muted brown
            glBegin(GL_LINES);
            glVertex2f(xrs, yrs);
            glVertex2f(xre, yre);
            glEnd();
        }
    }

    glPopMatrix();
}

//sId4
void sWindmill(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(1.2f, 1.8f, 1.0f);

//windmill lower
glBegin(GL_POLYGON);
glColor3ub(226, 224, 225); // Platinum
glVertex2f(-1.77f, -5.0f);   // Q8
glVertex2f(-2.02f, -6.68f);  // N8
glVertex2f(1.99f, -6.68f);   // O8
glVertex2f(1.73f, -5.01f);   // P8
glEnd();

//windmill middle

glBegin(GL_POLYGON);
glColor3ub(221, 218, 220); // Gainsboro
glVertex2f(-0.8f, -4.98f);   // R8
glVertex2f(0.75f, -5.01f);   // S8
glVertex2f(1.06f, -6.62f);   // U8
glVertex2f(-1.1f, -6.61f);   // T8
glEnd();

//windmill rightmost
glBegin(GL_POLYGON);
glColor3ub(201, 196, 199); // Pastel Gray
glVertex2f(0.75f, -5.01f);   // S8
glVertex2f(1.73f, -5.01f);   // P8
glVertex2f(1.99f, -6.68f);   // O8
glVertex2f(1.06f, -6.62f);   // U8
glEnd();

//windmill door
glBegin(GL_POLYGON);
glColor3ub(81, 78, 80); // Charcoal
glVertex2f(-0.37f, -6.57f);   // C9
glVertex2f(-0.34f, -6.15f);   // K9
glVertex2f(-0.37f, -5.78f);   // D9
glVertex2f(-0.13f, -5.53f);   // E9
glVertex2f(0.12f, -5.53f);    // F9
glVertex2f(0.31f, -5.75f);    // G9
glVertex2f(0.32f, -6.57f);    // H9
glEnd();


// LOWER PART LINES
glColor3ub(201, 196, 199); // Pastel Gray

// a9: M9-N9
glBegin(GL_LINES);
glVertex2f(-1.82f, -5.77f); // M9
glVertex2f(-1.68f, -5.77f); // N9
glEnd();

// b9: O9-P9
glBegin(GL_LINES);
glVertex2f(-1.69f, -5.16f); // O9
glVertex2f(-1.47f, -5.15f); // P9
glEnd();

// c9: Q9-R9
glBegin(GL_LINES);
glVertex2f(-1.4f, -5.41f); // Q9
glVertex2f(-1.07f, -5.41f); // R9
glEnd();

// d9: S9-T9
glBegin(GL_LINES);
glVertex2f(-0.84f, -5.26f); // S9
glVertex2f(-0.74f, -5.25f); // T9
glEnd();

// e9: U9-V9
glBegin(GL_LINES);
glVertex2f(-0.52f, -5.38f); // U9
glVertex2f(-0.34f, -5.4f);  // V9
glEnd();

// f9: W9-Z9
glBegin(GL_LINES);
glVertex2f(-0.25f, -5.13f); // W9
glVertex2f(-0.03f, -5.11f); // Z9
glEnd();


// g9: A10-B10
glBegin(GL_LINES);
glVertex2f(0.45f, -5.22f); // A10
glVertex2f(0.55f, -5.23f); // B10
glEnd();

// h9: C10-D10
glBegin(GL_LINES);
glVertex2f(0.7f, -5.59f); // C10
glVertex2f(0.47f, -5.61f); // D10
glEnd();


// i9: E10-F10
glBegin(GL_LINES);
glVertex2f(-1.36f, -5.8f); // E10
glVertex2f(-1.12f, -5.79f); // F10
glEnd();

// j9: G10-H10
glBegin(GL_LINES);
glVertex2f(-1.02f, -5.69f); // G10
glVertex2f(-0.82f, -5.69f); // H10
glEnd();

// k9: I10-J10
glBegin(GL_LINES);
glVertex2f(1.3f, -5.85f); // I10
glVertex2f(1.48f, -5.89f); // J10
glEnd();

// l9: K10-L10
glBegin(GL_LINES);
glVertex2f(1.46f, -5.61f); // K10
glVertex2f(1.57f, -5.6f);  // L10
glEnd();

glColor3ub(201, 196, 199); // Pastel Gray
// m9: L9-M9
glBegin(GL_LINES);
glVertex2f(-1.76f, -6.41f); // L9
glVertex2f(-1.56f, -6.41f); // M9
glEnd();

// n9: N10-O10
glBegin(GL_LINES);
glVertex2f(1.14749,-5.24611); // N10
glVertex2f(1.57f, -5.6f);  // O10
glEnd();

// o9: P10-Q10
glBegin(GL_LINES);
glVertex2f(0.51f, -6.36f); // P10
glVertex2f(0.78f, -6.38f); // Q10
glEnd();


// p9: Q10-R10
glBegin(GL_LINES);
glVertex2f(-1.05f, -6.24f); // Q10
glVertex2f(-1.23f, -6.19f); // R10
glEnd();

// q9: S10-T10
glBegin(GL_LINES);
glVertex2f(0.77f, -6.05f); // S10
glVertex2f(0.92f, -6.09f); // T10
glEnd();

// r9: U10-V10
glBegin(GL_LINES);
glVertex2f(1.14f, -6.22f); // U10
glVertex2f(1.28f, -6.21f); // V10
glEnd();

// s9: W10-Z10
glBegin(GL_LINES);
glVertex2f(-0.67f, -6.28f); // W10
glVertex2f(-0.52f, -6.28f); // Z10
glEnd();

// t9: L9-M9
glBegin(GL_LINES);
glVertex2f(-1.76f, -6.41f); // L9
glVertex2f(-1.56f, -6.41f); // M9
glEnd();

glColor3ub(132, 132, 130); // Battleship Grey

// m10: M10-N10
glBegin(GL_LINES);
glVertex2f(1.0f, -5.25f);   // M10
glVertex2f(1.16f, -5.28f);  // N10
glEnd();

// k10: I10-J10
glBegin(GL_LINES);
glVertex2f(1.3f, -5.85f);   // I10
glVertex2f(1.48f, -5.89f);  // J10
glEnd();

// r10: U10-V10
glBegin(GL_LINES);
glVertex2f(1.14f, -6.22f);  // U10
glVertex2f(1.28f, -6.21f);  // V10
glEnd();



// MILL UPPER WHOLE
glBegin(GL_POLYGON);
glColor3ub(221, 218, 220); // Gainsboro
glVertex2f(-1.5f, -5.0f);     // A9
glVertex2f(-1.14f, -0.77f);   // C11
glVertex2f(1.14f, -0.8f);     // F11
glVertex2f(1.5f, -5.0f);      // Z8
glEnd();

// MILL UPPER MIDDLE
glBegin(GL_POLYGON);
glColor3ub(201, 196, 198); // Pastel Gray
glVertex2f(-0.8f, -4.98f);    // R8
glVertex2f(-0.48f, -0.8f);    // G11
glVertex2f(0.47f, -0.8f);     // H11
glVertex2f(0.75f, -5.01f);    // S8
glEnd();

// MILL UPPER RIGHTMOST
glBegin(GL_POLYGON);
glColor3ub(183, 177, 178); // Taupe
glVertex2f(0.47f, -0.8f);     // H11
glVertex2f(1.14f, -0.8f);     // F11
glVertex2f(1.5f, -5.0f);      // Z8
glVertex2f(0.75f, -5.01f);    // S8
glEnd();

// MILL UPPER UPMOST DARK
glBegin(GL_POLYGON);
glColor3ub(162, 155, 157); // Dark Taupe
glVertex2f(-1.14f, -0.77f);   // C11
glVertex2f(1.14f, -0.8f);     // F11
glVertex2f(1.11f, -0.49f);    // E11
glVertex2f(-1.13f, -0.5f);    // D11
glEnd();

glColor3ub(132, 132, 130); // Battleship Grey

// r11: Q12-R12
glBegin(GL_LINES);
glVertex2f(-0.16f, -2.15f); // Q12
glVertex2f(-0.33f, -2.19f); // R12
glEnd();

// s11: S12-T12
glBegin(GL_LINES);
glVertex2f(-0.04f, -1.07f); // S12
glVertex2f(0.17f, -1.04f);  // T12
glEnd();

// t11: U12-V12
glBegin(GL_LINES);
glVertex2f(0.13f, -0.85f);  // U12
glVertex2f(0.24f, -0.87f);  // V12
glEnd();

// a11: W12-Z12
glBegin(GL_LINES);
glVertex2f(0.75f, -1.88f);  // W12
glVertex2f(0.92f, -1.88f);  // Z12
glEnd();

// b11: A13-B13
glBegin(GL_LINES);
glVertex2f(0.11f, -3.13f);  // A13
glVertex2f(0.33f, -3.11f);  // B13
glEnd();

// l11: G12-H12
glBegin(GL_LINES);
glVertex2f(-1.18f, -4.1f);  // G12
glVertex2f(-0.94f, -4.12f); // H12
glEnd();

// m11: I12-J12
glBegin(GL_LINES);
glVertex2f(-1.21f, -3.65f); // I12
glVertex2f(-1.03f, -3.66f); // J12
glEnd();

// n11: K12-L12
glBegin(GL_LINES);
glVertex2f(-0.46f, -3.39f); // K12
glVertex2f(-0.23f, -3.4f);  // L12
glEnd();

// p11: M12-N12
glBegin(GL_LINES);
glVertex2f(0.31f, -2.22f);  // M12
glVertex2f(0.51f, -2.2f);   // N12
glEnd();

// q11: O12-P12
glBegin(GL_LINES);
glVertex2f(0.28f, -1.98f);  // O12
glVertex2f(0.5f, -2.0f);    // P12
glEnd();

// h11: W11-Z11
glBegin(GL_LINES);
glVertex2f(0.4f, -3.43f);   // W11
glVertex2f(0.58f, -3.43f);  // Z11
glEnd();

// i11: A12-B12
glBegin(GL_LINES);
glVertex2f(0.74f, -3.29f);  // A12
glVertex2f(0.97f, -3.28f);  // B12
glEnd();

// j11: C12-D12
glBegin(GL_LINES);
glVertex2f(0.77f, -2.45f);  // C12
glVertex2f(1.04f, -2.43f);  // D12
glEnd();

// k11: E12-F12
glBegin(GL_LINES);
glVertex2f(0.99f, -2.76f);  // E12
glVertex2f(1.19f, -2.76f);  // F12
glEnd();

// e10: Q11-R11
glBegin(GL_LINES);
glVertex2f(0.52f, -4.1f);   // Q11
glVertex2f(0.71f, -4.09f);  // R11
glEnd();

// f11: S11-T11
glBegin(GL_LINES);
glVertex2f(0.96f, -4.38f);  // S11
glVertex2f(1.12f, -4.39f);  // T11
glEnd();

// g11: U11-V11
glBegin(GL_LINES);
glVertex2f(1.04f, -3.78f);  // U11
glVertex2f(1.24f, -3.8f);   // V11
glEnd();

// b10: K11-L11
glBegin(GL_LINES);
glVertex2f(-0.69f, -4.49f); // K11
glVertex2f(-0.5f, -4.5f);   // L11
glEnd();

// c10: M11-N11
glBegin(GL_LINES);
glVertex2f(-0.15f, -4.57f); // M11
glVertex2f(0.08f, -4.58f);  // N11
glEnd();

// d10: O11-P11
glBegin(GL_LINES);
glVertex2f(0.37f, -4.37f);  // O11
glVertex2f(0.55f, -4.37f);  // P11
glEnd();

// a10: I11-J11
glBegin(GL_LINES);
glVertex2f(-1.32f, -4.38f); // I11
glVertex2f(-1.13f, -4.37f); // J11
glEnd();

glColor3ub(132, 132, 130); // Battleship Grey

// c11: C13-D13
glBegin(GL_LINES);
glVertex2f(-1.2f, -2.85f);   // C13
glVertex2f(-0.94f, -2.86f);  // D13
glEnd();

// d11: E13-F13
glBegin(GL_LINES);
glVertex2f(-0.91f, -2.16f);  // E13
glVertex2f(-0.79f, -2.15f);  // F13
glEnd();

// e11: G13-H13
glBegin(GL_LINES);
glVertex2f(-1.07f, -1.74f);  // G13
glVertex2f(-0.93f, -1.72f);  // H13
glEnd();

// f12: I13-J13
glBegin(GL_LINES);
glVertex2f(-0.9f, -1.24f);   // I13
glVertex2f(-0.68f, -1.25f);  // J13
glEnd();

// g12: K13-L13
glBegin(GL_LINES);
glVertex2f(-1.0f, -1.1f);    // K13
glVertex2f(-0.86f, -1.0f);   // L13
glEnd();

// MILL LADDER TYPE DESIGN
float V8x = -1.71f;
float W8x =  1.65f;
int numLines = 10;

float xStartOffset = 0.15f; // How much to start right of V8x
float xEndOffset   = 0.15f; // How much to end left of W8x

float xStart = V8x + xStartOffset;
float xEnd   = W8x - xEndOffset;

for (int i = 0; i < numLines; ++i) {
    float t = (float)i / (numLines - 1); // 0 to 1
    float x = xStart + (xEnd - xStart) * t;
    float yTop = -4.69f;
    float yBot = -5.0f;

    glBegin(GL_LINES);
    glColor3ub(118, 115, 115); // Battleship Gray
    glVertex2f(x, yTop);
    glVertex2f(x, yBot);
    glEnd();
}

glLineWidth(2);
glBegin(GL_LINES);
glColor3ub(118, 115, 115); // Battleship Gray
glVertex2f(-1.71f, -4.68f);   // V8
glVertex2f(1.65f, -4.68f);    // W8
glEnd();

sMilWindow(0,-4,0);
sMilWindow(0,-2.9,0);
sMilWindow(0,-1.8,0);

//MILL roof whole
glBegin(GL_POLYGON);
glColor3ub(186, 110, 97); // Cedar
glVertex2f(-1.21f, -0.23f);   // N13
glVertex2f(-1.0f, 0.5f);      // S13
glVertex2f(-0.56f, 1.28f);    // T13
glVertex2f(0.0f, 2.0f);       // Q13
glVertex2f(0.55f, 1.29f);     // U13
glVertex2f(1.0f, 0.5f);       // V13
glVertex2f(1.25f, -0.22f);    // O13
glEnd();

//mill roof side
glBegin(GL_POLYGON);
glColor3ub(159, 99, 87); // Rosewood
glVertex2f(0.0f, 2.0f);       // Q13
glVertex2f(0.21f, 1.02f);     // W13
glVertex2f(0.26f, 0.42f);     // Z13
glVertex2f(0.24f, -0.22f);    // R13
glVertex2f(1.25f, -0.22f);    // O13
glVertex2f(1.0f, 0.5f);       // V13
glVertex2f(0.55f, 1.29f);     // U13
glEnd();

//mill roof lower gray
glBegin(GL_POLYGON);
glColor3ub(201, 196, 198); // Pastel Gray
glVertex2f(-1.21f, -0.23f);   // N13
glVertex2f(1.25f, -0.22f);    // O13
glVertex2f(1.28f, -0.49f);    // P13
glVertex2f(-1.25f, -0.44f);   // M13
glEnd();


sWindmillblade(0,0,0);
sMilWindow(0,0,0);



        glPopMatrix();
}

//sId6.1
void circle(GLfloat rx,GLfloat ry,GLfloat cx,GLfloat cy) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx,cy);
    for(int i=0; i<=360; i++) {
        float angle = 3.1416f * i/180;
        float x = rx * cosf(angle);
        float y = ry * sinf(angle);
        glVertex2f((x+cx),(y+cy));
    }
    glEnd();
}

//sId7
void sModernWindmill(float x, float y, float scale) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);

    // Draw windmill leg (FEDG)
    glBegin(GL_POLYGON);
    glColor3f(0.4f, 0.4f, 0.4f);  // Darker grey color
    glVertex2f(-0.03f, -0.01f);
    glVertex2f(0.02f, -0.01f);
    glVertex2f(0.03f, -1.3f);
    glVertex2f(-0.04f, -1.3f);
    glEnd();

    // Motor part (H1I1J1K1L1M1)
    glBegin(GL_POLYGON);
    glColor3f(0.35f, 0.35f, 0.35f);  // Even darker grey for motor
    glVertex2f(-0.04f, -0.03f);
    glVertex2f(-0.02f, -0.03f);
    glVertex2f(0.08f, -0.04f);
    glVertex2f(0.08f, 0.0f);
    glVertex2f(0.08f, 0.02f);
    glVertex2f(-0.02f, 0.04f);
    glEnd();

    float centerX = -0.015f;
    float centerY = 0.025f;

    glPushMatrix();
    glTranslatef(centerX, centerY, 0.0f);
    glRotatef(_angle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-centerX, -centerY, 0.0f);

    // First blade (JKLMNOPHI)
    glBegin(GL_POLYGON);
    glColor3f(0.6f, 0.6f, 0.6f);  // Medium grey for blades
    glVertex2f(-0.39f, -0.15f);
    glVertex2f(-0.38f, -0.15f);
    glVertex2f(-0.15f, -0.07f);
    glVertex2f(-0.1f, -0.06f);
    glVertex2f(-0.08f, -0.05f);
    glVertex2f(-0.05f, -0.03f);
    glVertex2f(-0.03f, -0.01f);
    glVertex2f(-0.04f, 0.01f);
    glVertex2f(-0.16f, -0.04f);
    glEnd();

    // Second blade (RWVUTS)
    glBegin(GL_POLYGON);
    glVertex2f(-0.02f, -0.02f);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.06f, -0.05f);
    glVertex2f(0.1f, -0.12f);
    glVertex2f(0.24f, -0.31f);
    glVertex2f(0.24f, -0.32f);
    glEnd();

    // Third blade (ZA1B1C1D1E1F1G1)
    glBegin(GL_POLYGON);
    glVertex2f(-0.02f, 0.02f);
    glVertex2f(0.0f, 0.02f);
    glVertex2f(0.08f, 0.39f);
    glVertex2f(0.05f, 0.34f);
    glVertex2f(0.04f, 0.29f);
    glVertex2f(0.0f, 0.15f);
    glVertex2f(-0.01f, 0.1f);
    glVertex2f(-0.02f, 0.05f);
    glEnd();

    glPopMatrix();

    // Draw circle (N1O1)
    glBegin(GL_POLYGON);
    glColor3f(0.45f, 0.45f, 0.45f);  // Darker grey for circle
    const float radius = 0.035f;
    const int segments = 100;
    for(int i = 0; i < segments; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(segments);
        float x = radius * cosf(theta);
        float y = radius * sinf(theta);
        glVertex2f(x + centerX, y + centerY);
    }
    glEnd();

    glPopMatrix();
}

//sId10
void sTree(float x, float y) {


    // Draw trunk (gradient, slightly tapered)
    glBegin(GL_QUADS);
        glColor3f(0.45f, 0.23f, 0.07f);  // Darker brown at base
        glVertex2f(x - 0.38f, y);
        glVertex2f(x + 0.38f, y);
        glColor3f(0.65f, 0.35f, 0.13f);  // Lighter brown at top
        glVertex2f(x + 0.23f, y + 4.2f);
        glVertex2f(x - 0.23f, y + 4.2f);
    glEnd();

    // Draw a few branches (lines)
    glLineWidth(2.0f);
    glColor3f(0.45f, 0.23f, 0.07f);
    glBegin(GL_LINES);
        glVertex2f(x, y + 2.8f); glVertex2f(x - 0.9f, y + 4.5f);
        glVertex2f(x, y + 3.2f); glVertex2f(x + 1.0f, y + 5.0f);
        glVertex2f(x, y + 3.6f); glVertex2f(x - 0.6f, y + 5.6f);
    glEnd();

    // Swaying leaves (rotated around top of trunk)
    glPushMatrix();
    glTranslatef(x, y + 4.2f, 0);
    glRotatef(10 * sin(angle), 0, 0, 1);
    glTranslatef(-x, -(y + 4.2f), 0);

    // Draw multiple overlapping leaf clusters (slightly larger, higher)
    struct LeafCluster {
        float dx, dy, r, g, b, scale;
    } clusters[] = {
        {0.00f, 1.0f, 0.0f, 0.6f, 0.0f, 1.25f},
        {-0.85f, 0.65f, 0.1f, 0.7f, 0.1f, 1.0f},
        {0.85f, 0.65f, 0.1f, 0.5f, 0.0f, 0.9f},
        {-0.6f, 1.4f, 0.0f, 0.5f, 0.1f, 0.8f},
        {0.6f, 1.4f, 0.0f, 0.7f, 0.2f, 0.8f},
        {0.00f, 1.7f, 0.1f, 0.8f, 0.1f, 0.95f}
    };
    for (int c = 0; c < 6; ++c) {
        glColor3f(clusters[c].r, clusters[c].g, clusters[c].b);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x + clusters[c].dx, y + 4.2f + clusters[c].dy);
        for (int j = 0; j <= 24; ++j) {
            float theta = 2.0f * 3.1416f * float(j) / 24.0f;
            float dx = 1.0f * clusters[c].scale * cosf(theta);
            float dy = 1.0f * clusters[c].scale * sinf(theta);
            glVertex2f(x + clusters[c].dx + dx, y + 4.2f + clusters[c].dy + dy);
        }
        glEnd();
    }

    glPopMatrix();
}

//sId11
void drawTreeSilhouette(float x, float y) {

    glColor3f(0.2f, 0.2f, 0.2f);


    glBegin(GL_QUADS);
        glVertex2f(x - 0.15f, y);
        glVertex2f(x + 0.15f, y);
        glVertex2f(x + 0.09f, y + 1.2f);
        glVertex2f(x - 0.09f, y + 1.2f);
    glEnd();

    // Draw a few branches (lines, dark gray, slightly bigger and thicker)
    glLineWidth(2.0f); // Slightly thicker
    glBegin(GL_LINES);
        glVertex2f(x, y + 0.8f);  glVertex2f(x - 0.45f, y + 1.6f);   // longer
        glVertex2f(x, y + 0.95f); glVertex2f(x + 0.55f, y + 1.9f);   // longer
        glVertex2f(x, y + 1.1f);  glVertex2f(x - 0.3f, y + 2.2f);    // longer
    glEnd();

    // Draw leaves (overlapping dark gray circles, LARGER)
    struct LeafCluster {
        float dx, dy, scale;
    } clusters[] = {
        {0.00f, 0.7f, 0.85f},
        {-0.5f, 0.4f, 0.65f},
        {0.5f, 0.4f, 0.60f},
        {-0.35f, 1.1f, 0.55f},
        {0.35f, 1.1f, 0.55f},
        {0.00f, 1.4f, 0.65f}
    };
    for (int c = 0; c < 6; ++c) {
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x + clusters[c].dx, y + 1.2f + clusters[c].dy);
        for (int j = 0; j <= 24; ++j) {
            float theta = 2.0f * 3.1416f * float(j) / 24.0f;
            float dx = 0.35f * clusters[c].scale * cosf(theta);
            float dy = 0.35f * clusters[c].scale * sinf(theta);
            glVertex2f(x + clusters[c].dx + dx, y + 1.2f + clusters[c].dy + dy);
        }
        glEnd();
    }
}

//sId6 - ANIM8
void cloud() {
    // Cloud movement: p animates from -40 to 40 (left to right)
    float cloudSpeed = 0.01f;
    float cloudStart = -40.0f;
    float cloudEnd = 40.0f;
if (isRaining)
    glColor3ub(120, 120, 130); // dark gray clouds
else{
    // --- Cloud 1 (top right) ---
    glColor3ub(232,241,255);
    circle(2.5, 1.2, p + 10, 16);
    glColor3ub(252,254,255);
    circle(2.0, 1.0, p + 12, 16);
    glColor3ub(232,241,255);
    circle(1.8, 1.1, p + 8.5, 15.5);
    glColor3ub(221,229,247);
    circle(1.2, 0.8, p + 11.5, 15.5);

    // --- Cloud 2 (center) ---
    glColor3ub(232,241,255);
    circle(2.2, 1.0, p - 2, 18);
    glColor3ub(252,254,255);
    circle(1.7, 0.8, p + 0, 18.5);
    glColor3ub(232,241,255);
    circle(1.5, 0.7, p - 3, 17.5);

    // --- Cloud 3 (left) ---
    glColor3ub(232,241,255);
    circle(2.0, 1.0, p - 15, 14);
    glColor3ub(252,254,255);
    circle(1.5, 0.7, p - 13, 14.5);
    glColor3ub(221,229,247);
    circle(1.0, 0.6, p - 17, 14.2);

    // --- Cloud 4 (lower right) ---
    glColor3ub(232,241,255);
    circle(1.8, 0.8, p + 15, 10);
    glColor3ub(252,254,255);
    circle(1.2, 0.6, p + 17, 10.5);
}
    // Animate p
    if (cloudMoving) {
        if (p < cloudEnd)
            p += cloudSpeed;
        else
            p = cloudStart;
    }
}

//ANIM13
void sBackgroundDay(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);

    // **Sky Gradient (Crisp Blue to Soft Cyan)**
    glBegin(GL_POLYGON);
    if (isRaining)
    glColor3ub(130, 140, 150);    // Dark rainy blue
else{
    glColor3ub(100, 180, 255);    // Bright Sky Blue (top-left)
    glVertex2f(-20.0f, 20.0f);    // Top-left corner

    glColor3ub(150, 210, 240);    // Soft Cyan (top-right)
    glVertex2f(20.0f, 20.0f);     // Top-right corner

    glColor3ub(170, 220, 240);    // Light Powder Blue (bottom-right)
    glVertex2f(20.0f, 0.0f);      // Transition to grass

    glColor3ub(120, 190, 240);    // Medium Sky Blue (bottom-left)
    glVertex2f(-20.0f, 0.0f);     // Transition to grass
    glEnd();}
// Original horizon line (keep this)
glLineWidth(1.0);
glBegin(GL_LINES);
glColor3ub(90, 140, 200);     // Horizon Blue
glVertex2f(-20.0f, 0.0f);
glVertex2f(20.0f, 0.0f);
glEnd();

// Continuous mountain range across the horizon
glBegin(GL_TRIANGLE_STRIP);  // More efficient than individual triangles
glColor3ub(70, 90, 110);    // Dark mountain color

float mountainStart = -20.0f;
float mountainEnd = 20.0f;
float segmentWidth = 1.0f;   // Distance between mountain points
float baseHeight = 0.0f;
float maxPeakHeight = 1.5f;  // Increased from 0.8f to make bigger

// Generate random-ish mountain profile
for (float x = mountainStart; x <= mountainEnd; x += segmentWidth) {
    // Calculate height with some variation
    float heightVariation = (0.3f + 0.7f) * fabs(sin(x * 0.5f)) * cos(x * 0.3f);
    float peakHeight = baseHeight + maxPeakHeight * heightVariation;

    // Add point at base and at peak
    glVertex2f(x, baseHeight);
    glVertex2f(x + segmentWidth * 0.5f, peakHeight);
}
glVertex2f(mountainEnd, baseHeight);  // Final point to complete the range
glEnd();

// Secondary smaller hills in front
glBegin(GL_TRIANGLE_STRIP);
glColor3ub(90, 110, 130);  // Lighter hill color
float hillMaxHeight = maxPeakHeight * 0.6f;

for (float x = mountainStart; x <= mountainEnd; x += segmentWidth * 1.5f) {
    float heightVariation = 0.2f + 0.5f * fabs(cos(x * 0.7f)) * sin(x * 0.4f);
    float hillHeight = baseHeight + hillMaxHeight * heightVariation;

    glVertex2f(x, baseHeight);
    glVertex2f(x + segmentWidth * 0.75f, hillHeight);
}
glVertex2f(mountainEnd, baseHeight);
glEnd();
  // **Grassy Field (Fresh Green to Earthy Light Green)**
glBegin(GL_POLYGON);
glColor3ub(140, 220, 90);     // Light Vibrant Spring Green (top edge)
glVertex2f(-20.0f, 0.0f);     // Top-left

glColor3ub(110, 180, 90);      // Lighter Medium Forest Green (middle)
glVertex2f(20.0f, 0.0f);      // Top-right

glColor3ub(80, 130, 60);      // Lighter Deep Moss Green (bottom-right)
glVertex2f(20.0f, -20.0f);    // Bottom-right

glColor3ub(80, 130, 60);      // Lighter Deep Moss Green (bottom-left)
glVertex2f(-20.0f, -20.0f);   // Bottom-left
glEnd();

/// --- Foreground Hills (muted, low, for smooth transition to grass) ---
glBegin(GL_POLYGON);
glColor3ub(90, 120, 80); // Muted green, less saturated than grass
glVertex2f(-20.0f, 0.0f);
glVertex2f(-18.0f, 0.15f);
glVertex2f(-16.0f, 0.25f);
glVertex2f(-14.0f, 0.10f);
glVertex2f(-12.0f, 0.22f);
glVertex2f(-10.0f, 0.08f);
glVertex2f(-8.0f, 0.18f);
glVertex2f(-6.0f, 0.12f);
glVertex2f(-4.0f, 0.20f);
glVertex2f(-2.0f, 0.09f);
glVertex2f(0.0f, 0.17f);
glVertex2f(2.0f, 0.11f);
glVertex2f(4.0f, 0.19f);
glVertex2f(6.0f, 0.07f);
glVertex2f(8.0f, 0.16f);
glVertex2f(10.0f, 0.10f);
glVertex2f(12.0f, 0.18f);
glVertex2f(14.0f, 0.08f);
glVertex2f(16.0f, 0.15f);
glVertex2f(18.0f, 0.12f);
glVertex2f(20.0f, 0.0f);
glEnd();

// --- Optional: Thin dark line for separation ---
glLineWidth(12.0f);
glBegin(GL_LINE_STRIP);
glColor3ub(60, 80, 60); // Dark green
glVertex2f(-20.0f, 0.0f);
glVertex2f(-18.0f, 0.15f);
glVertex2f(-16.0f, 0.25f);
glVertex2f(-14.0f, 0.10f);
glVertex2f(-12.0f, 0.22f);
glVertex2f(-10.0f, 0.08f);
glVertex2f(-8.0f, 0.18f);
glVertex2f(-6.0f, 0.12f);
glVertex2f(-4.0f, 0.20f);
glVertex2f(-2.0f, 0.09f);
glVertex2f(0.0f, 0.17f);
glVertex2f(2.0f, 0.11f);
glVertex2f(4.0f, 0.19f);
glVertex2f(6.0f, 0.07f);
glVertex2f(8.0f, 0.16f);
glVertex2f(10.0f, 0.10f);
glVertex2f(12.0f, 0.18f);
glVertex2f(14.0f, 0.08f);
glVertex2f(16.0f, 0.15f);
glVertex2f(18.0f, 0.12f);
glVertex2f(20.0f, 0.0f);
glEnd();

    glPopMatrix();
}


void sBackgroundNight(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);

    // --- Night Sky Gradient (Deep Blue to Midnight Blue) ---
    glBegin(GL_POLYGON);
    glColor3ub(15, 20, 40);    // Deep Night Blue (top-left)
    glVertex2f(-20.0f, 20.0f);

    glColor3ub(30, 40, 70);    // Slightly lighter (top-right)
    glVertex2f(20.0f, 20.0f);

    glColor3ub(40, 50, 80);    // Lower sky (bottom-right)
    glVertex2f(20.0f, 0.0f);

    glColor3ub(25, 30, 50);    // Lower sky (bottom-left)
    glVertex2f(-20.0f, 0.0f);
    glEnd();

    // --- Horizon Line ---
    glLineWidth(1.0);
    glBegin(GL_LINES);
    glColor3ub(40, 60, 90);     // Horizon Blue
    glVertex2f(-20.0f, 0.0f);
    glVertex2f(20.0f, 0.0f);
    glEnd();

    // --- Mountains (same as day, but darker) ---
    glBegin(GL_TRIANGLE_STRIP);
    glColor3ub(30, 35, 50);    // Very dark mountain color
    float mountainStart = -20.0f;
    float mountainEnd = 20.0f;
    float segmentWidth = 1.0f;
    float baseHeight = 0.0f;
    float maxPeakHeight = 1.5f;
    for (float x = mountainStart; x <= mountainEnd; x += segmentWidth) {
        float heightVariation = (0.3f + 0.7f) * fabs(sin(x * 0.5f)) * cos(x * 0.3f);
        float peakHeight = baseHeight + maxPeakHeight * heightVariation;
        glVertex2f(x, baseHeight);
        glVertex2f(x + segmentWidth * 0.5f, peakHeight);
    }
    glVertex2f(mountainEnd, baseHeight);
    glEnd();

    // --- Smaller Hills (darker) ---
    glBegin(GL_TRIANGLE_STRIP);
    glColor3ub(40, 50, 60);
    float hillMaxHeight = maxPeakHeight * 0.6f;
    for (float x = mountainStart; x <= mountainEnd; x += segmentWidth * 1.5f) {
        float heightVariation = 0.2f + 0.5f * fabs(cos(x * 0.7f)) * sin(x * 0.4f);
        float hillHeight = baseHeight + hillMaxHeight * heightVariation;
        glVertex2f(x, baseHeight);
        glVertex2f(x + segmentWidth * 0.75f, hillHeight);
    }
    glVertex2f(mountainEnd, baseHeight);
    glEnd();

    // --- Grassy Field (dark green) ---
    glBegin(GL_POLYGON);
    glColor3ub(40, 70, 30);     // Dark green
    glVertex2f(-20.0f, 0.0f);
    glColor3ub(30, 60, 25);     // Even darker
    glVertex2f(20.0f, 0.0f);
    glColor3ub(20, 40, 15);
    glVertex2f(20.0f, -20.0f);
    glColor3ub(20, 40, 15);
    glVertex2f(-20.0f, -20.0f);
    glEnd();

    // --- Foreground Hills (dark muted green) ---
    glBegin(GL_POLYGON);
    glColor3ub(30, 50, 30);
    glVertex2f(-20.0f, 0.0f);
    glVertex2f(-18.0f, 0.15f);
    glVertex2f(-16.0f, 0.25f);
    glVertex2f(-14.0f, 0.10f);
    glVertex2f(-12.0f, 0.22f);
    glVertex2f(-10.0f, 0.08f);
    glVertex2f(-8.0f, 0.18f);
    glVertex2f(-6.0f, 0.12f);
    glVertex2f(-4.0f, 0.20f);
    glVertex2f(-2.0f, 0.09f);
    glVertex2f(0.0f, 0.17f);
    glVertex2f(2.0f, 0.11f);
    glVertex2f(4.0f, 0.19f);
    glVertex2f(6.0f, 0.07f);
    glVertex2f(8.0f, 0.16f);
    glVertex2f(10.0f, 0.10f);
    glVertex2f(12.0f, 0.18f);
    glVertex2f(14.0f, 0.08f);
    glVertex2f(16.0f, 0.15f);
    glVertex2f(18.0f, 0.12f);
    glVertex2f(20.0f, 0.0f);
    glEnd();

    // --- Optional: Thin dark line for separation ---
    glLineWidth(12.0f);
    glBegin(GL_LINE_STRIP);
    glColor3ub(20, 30, 20);
    glVertex2f(-20.0f, 0.0f);
    glVertex2f(-18.0f, 0.15f);
    glVertex2f(-16.0f, 0.25f);
    glVertex2f(-14.0f, 0.10f);
    glVertex2f(-12.0f, 0.22f);
    glVertex2f(-10.0f, 0.08f);
    glVertex2f(-8.0f, 0.18f);
    glVertex2f(-6.0f, 0.12f);
    glVertex2f(-4.0f, 0.20f);
    glVertex2f(-2.0f, 0.09f);
    glVertex2f(0.0f, 0.17f);
    glVertex2f(2.0f, 0.11f);
    glVertex2f(4.0f, 0.19f);
    glVertex2f(6.0f, 0.07f);
    glVertex2f(8.0f, 0.16f);
    glVertex2f(10.0f, 0.10f);
    glVertex2f(12.0f, 0.18f);
    glVertex2f(14.0f, 0.08f);
    glVertex2f(16.0f, 0.15f);
    glVertex2f(18.0f, 0.12f);
    glVertex2f(20.0f, 0.0f);
    glEnd();

    // --- Moon (top right) ---
    float moonX = 13.0f, moonY = 14.0f, moonRadius = 2.2f;
    int moonSegments = 100;
    glColor3ub(240, 240, 220); // Pale yellowish white
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(moonX, moonY);
    for (int i = 0; i <= moonSegments; ++i) {
        float angle = 2.0f * 3.1415926f * i / moonSegments;
        glVertex2f(moonX + cos(angle) * moonRadius, moonY + sin(angle) * moonRadius);
    }
    glEnd();
    // Crescent effect (draw a smaller dark circle offset to the right)
    glColor3ub(30, 40, 70); // Night sky color
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(moonX + 0.7f, moonY + 0.5f);
    for (int i = 0; i <= moonSegments; ++i) {
        float angle = 2.0f * 3.1415926f * i / moonSegments;
        glVertex2f(moonX + 0.7f + cos(angle) * (moonRadius * 0.8f), moonY + 0.5f + sin(angle) * (moonRadius * 0.8f));
    }
    glEnd();

    // --- Stars (randomly placed, dotted) ---
    srand(42); // Fixed seed for repeatability; remove for true randomness
    glPointSize(2.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i < 80; ++i) {
        float sx = ((float)rand() / RAND_MAX) * 40.0f - 20.0f; // -20 to 20
        float sy = ((float)rand() / RAND_MAX) * 20.0f + 2.0f;  // 2 to 22 (above horizon)
        glColor3ub(220 + rand() % 36, 220 + rand() % 36, 220 + rand() % 36); // Slightly varied white
        glVertex2f(sx, sy);
    }
    glEnd();

    glPopMatrix();
}

//sId5 - ANIM9
void drawSun(float x, float y, float radius) {
   // glScalef(s, s, 1.0f);
    // Draw sun rays (lines radiating outward)
    glBegin(GL_LINES);
    glColor3ub(255, 255, 150);  // Bright yellow
    for (int i = 0; i < 360; i += 30) {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(x, y);
        glVertex2f(x + cos(angle) * radius * 1.5f,
                  y + sin(angle) * radius * 1.5f);
    }
    glEnd();

    // Draw sun core (gradient circle)
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i++) {
        float angle = i * 3.14159f / 180.0f;
        // Gradient from bright yellow at center to orange at edges
        float ratio = (float)i / 360.0f;
        glColor3ub(255, 255 - ratio * 100, 100 - ratio * 50);
        glVertex2f(x + cos(angle) * radius,
                  y + sin(angle) * radius);
    }
    glEnd();
}

//ANIM12
void sBgNight() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    sBackgroundNight(0,0,0);
    sTree(7.0f, -7.0f); // beside house right
    sTree(-6.0f, -7.0f);    // beside house left
    sTree(-19.0f, -7.0f); //leftmost 1
    sTree(-16.0f, -7.0f);  //leftmost 2
    sTree(-17.5f, -10.0f);  //leftmost lower middle
    sTree(-19.0f, -13.0f);
    sTree(-16.0f, -13.0f);
    sTree(-17.5f, -16.0f);  //leftmost lower middle
    sTree(17.5f, -7.0f);
    sTree(18.5f, -10.0f);
    sTree(16.5f, -13.0f);
    sTree(18.5f, -16.0f);
    sRailTrack(-10,0,0);
    sWholeTrain(29,0,0);
    sModernWindmill(6,3.9,3);
    sModernWindmill(-6,3.9,3);
    sModernWindmill(-9,3.9,3);
    sModernWindmill(9,3.9,3);
    sModernWindmill(-3,3.9,3);
    sModernWindmill(0,3.9,3);
    sModernWindmill(3,3.9,3);
    //sHouse(10.5,5,0,0.5,0.5,1); //small in horizon
    sHouse(-13.5,7,0,1,1.4,1); //bigger beside windmill
    sWindmill(-11.4,5,0); //left
    sWindmill(13,5,0); //right
    drawTreeSilhouette(-17.3f, 0.0f);
    drawTreeSilhouette(-18.3f, 0.0f);
    drawTreeSilhouette(-19.3f, 0.0f);
    drawTreeSilhouette(-16.3f, 0.0f);
    drawTreeSilhouette(-15.3f, 0.0f);
    drawTreeSilhouette(-14.0f, 0.0f);
    drawTreeSilhouette(15.5f, 0.0f);
    drawTreeSilhouette(17.1f, 0.0f);
    drawTreeSilhouette(18.9f, 0.0f);

    // --- Darken everything with a transparent black overlay ---
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.0f, 0.0f, 0.0f, 0.4f); // 40% opacity
    glBegin(GL_QUADS);
    glVertex2f(-20.0f, -20.0f);
    glVertex2f(20.0f, -20.0f);
    glVertex2f(20.0f, 20.0f);
    glVertex2f(-20.0f, 20.0f);
    glEnd();
    glDisable(GL_BLEND);

    glFlush();
}

//================================================================================
// Geometric Primitive Functions 3rd scene
//================================================================================

void mDrawCircle(float cx, float cy, float r, int num_segments) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= num_segments; i++) {
        float theta = i * 2.0f * PI / num_segments;
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}
void mDrawSunOrMoon(float x, float y, float z, float scale) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x,y,z);
    glScalef(scale,scale,1.0f);

    if (mSceneMode == 1) { // Day Sun
        glColor3ub(255, 204, 0);
        mDrawCircle(0, 0, 1.0f, 40);
    } else if (mSceneMode == 0) { // Dusk Sun
        glColor4ub(255, 220, 150, 200);
        mDrawCircle(0, 0, 1.0f, 40);
    } else { // Night Moon
        glColor3ub(220, 220, 210);
        mDrawCircle(0, 0, 1.0f, 40);
    }

    glPopMatrix();
}

void mDrawSemiCircle(float cx, float cy, float r, int num_segments) {
    glBegin(GL_POLYGON);
    for (int i = 0; i <= num_segments; i++) {
        float theta = i * (float)PI / num_segments;
        float x = r * (float)cos(theta);
        float y = r * (float)sin(theta);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

void mDrawSpire(float cx, float y_base, float height) {
    float base_width = height * 0.5f;
    float triangle_height = height * 0.4f;
    float stack_height = height * 0.4f;
    float shaft_height = height * 0.2f;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, y_base + triangle_height * 0.7f);
    glVertex2f(cx - base_width / 2.0f, y_base);
    glVertex2f(cx, y_base + triangle_height);
    glVertex2f(cx + base_width / 2.0f, y_base);
    glEnd();
    float y_triangle_tip = y_base + triangle_height;
    float r1 = stack_height / 4.0f * 0.5f;
    float r2 = r1 * 0.8f;
    float r3 = r2 * 0.8f;
    float y_circle1_center = y_triangle_tip + r1;
    float y_circle2_center = y_circle1_center + r1 + r2;
    float y_circle3_center = y_circle2_center + r2 + r3;
    mDrawCircle(cx, y_circle1_center, r1, 20);
    mDrawCircle(cx, y_circle2_center, r2, 20);
    mDrawCircle(cx, y_circle3_center, r3, 20);
    float shaft_start_y = y_circle3_center + r3;
    glBegin(GL_LINES);
    glVertex2f(cx, shaft_start_y);
    glVertex2f(cx, shaft_start_y + shaft_height);
    glEnd();
}

//================================================================================
// Scene Element Drawing Functions
//================================================================================

void mDrawSky(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);

    if (mSceneMode == 1) { // Day Mode
        glBegin(GL_QUADS);
        glColor3ub(0, 119, 209);
        glVertex2f(-20.0f, 20.0f);
        glVertex2f( 20.0f, 20.0f);
        glColor3ub(122, 184, 222);
        glVertex2f( 20.0f, 4.0f);
        glVertex2f(-20.0f, 4.0f);
        glEnd();
    } else if (mSceneMode == 0) { // Dusk Mode
        glBegin(GL_QUADS);
        glColor3ub(255, 100, 50);
        glVertex2f(-20.0f, 20.0f);
        glVertex2f( 20.0f, 20.0f);
        glColor3ub(255, 180, 100);
        glVertex2f( 20.0f, 4.0f);
        glVertex2f(-20.0f, 4.0f);
        glEnd();
    } else { // Night Mode
        glBegin(GL_QUADS);
        glColor3ub(10, 5, 30);
        glVertex2f(-20.0f, 20.0f);
        glVertex2f( 20.0f, 20.0f);
        glColor3ub(20, 15, 60);
        glVertex2f( 20.0f, 4.0f);
        glVertex2f(-20.0f, 4.0f);
        glEnd();
    }
    glPopMatrix();
}
void mDrawSun(float x, float y, float z, float scale) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x,y,z);
    glScalef(scale,scale,1.0f);

    if (mSceneMode == 1) { // Day Sun
        glColor3ub(255, 204, 0);
    } else { // Dusk Sun
        glColor4ub(255, 220, 150, 200);
    }
    mDrawCircle(0, 0, 1.0f, 40);

    glPopMatrix();
}

void mDrawCloud(float x, float y, float z, float scale) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x,y,z);
    glScalef(scale,scale,1.0f);

    if (mSceneMode == 1) { // Day mode clouds
        glColor3ub(255, 255, 255);
    } else if (mSceneMode == 0) { // Sunset mode clouds
        glColor4ub(240, 220, 210, 230);
    } else { // Night mode clouds
        glColor4ub(80, 80, 90, 180);
    }

    mDrawCircle(-1.5f, 0.0f, 1.0f, 30);
    mDrawCircle(0.0f, 0.0f, 1.0f, 30);
    mDrawCircle(1.5f, 0.0f, 1.0f, 30);
    glPopMatrix();
}

void mBird(float x, float y, float z, float scale) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(scale, scale, 1.0f);
    glColor3ub(0, 0, 0);
    glBegin(GL_POLYGON);
    glVertex2f(0.1f, 0.0f);
    glVertex2f(0.11f, -0.01f);
    glVertex2f(0.12f, -0.02f);
    glVertex2f(0.16f, -0.03f);
    glVertex2f(0.19f, -0.01f);
    glVertex2f(0.201f, 0.0f);
    glEnd();
    mDrawCircle(0.182f, 0.001f, 0.01f, 20);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.175f, 0.0f);
    glVertex2f(0.15f, 0.0f);
    glVertex2f(0.14f, 0.04f);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(0.175f, 0.0f);
    glVertex2f(0.144f, 0.0f);
    glVertex2f(0.12f, 0.03f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(-0.02f, 0.0f);
    glVertex2f(-0.01f, -0.01f);
    glVertex2f(0.0f, -0.02f);
    glVertex2f(0.04f, -0.03f);
    glVertex2f(0.07f, -0.01f);
    glVertex2f(0.081f, 0.0f);
    glEnd();
    mDrawCircle(0.062f, 0.001f, 0.01f, 20);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.055f, 0.0f);
    glVertex2f(0.03f, 0.0f);
    glVertex2f(0.02f, 0.04f);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(0.055f, 0.0f);
    glVertex2f(0.024f, 0.0f);
    glVertex2f(0.0f, 0.03f);
    glEnd();
    glPopMatrix();
}
void mDrawSkyElements() {
    float sunMoonX = (mSceneMode == 2) ? -12.0f : 12.0f;
    float sunMoonY = (mSceneMode == 2) ? 15.0f : mSunY;
    mDrawSunOrMoon(sunMoonX, sunMoonY, 0.0f, 3.0f);
    mDrawCloud(mCloud1X, 13.5f, 0.0f, 1.8f);
    mDrawCloud(mCloud2X, 15.0f, 0.0f, 2.0f);
    if(mSceneMode != 2){
        mBird(mBird1X, 12.0f, 0.0f, 12.0f);
        mBird(mBird2X, 14.0f, 0.0f, 10.0f);
    }}



void mDrawMountains(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glBegin(GL_TRIANGLES);
    if (mSceneMode == 2) { // Night Colors
        glColor3ub(45, 50, 60);
        glVertex2f(-12.0f, 10.0f);
        glColor3ub(25, 30, 40);
        glVertex2f(-20.0f, 4.0f);
        glVertex2f(-4.0f, 4.0f);
        glColor3ub(45, 50, 60);
        glVertex2f(0.0f, 15.0f);
        glColor3ub(25, 30, 40);
        glVertex2f(-8.0f, 4.0f);
        glVertex2f(8.0f, 4.0f);
        glColor3ub(45, 50, 60);
        glVertex2f(14.0f, 12.0f);
        glColor3ub(25, 30, 40);
        glVertex2f(6.0f, 4.0f);
        glVertex2f(20.0f, 4.0f);
    } else { // Day/Dusk Colors
        glColor3ub(130, 135, 145);
        glVertex2f(-12.0f, 10.0f);
        glColor3ub(80, 90, 110);
        glVertex2f(-20.0f, 4.0f);
        glVertex2f(-4.0f, 4.0f);
        glColor3ub(130, 135, 145);
        glVertex2f(0.0f, 15.0f);
        glColor3ub(80, 90, 110);
        glVertex2f(-8.0f, 4.0f);
        glVertex2f(8.0f, 4.0f);
        glColor3ub(130, 135, 145);
        glVertex2f(14.0f, 12.0f);
        glColor3ub(80, 90, 110);
        glVertex2f(6.0f, 4.0f);
        glVertex2f(20.0f, 4.0f);
    }
    glEnd();
    glBegin(GL_TRIANGLES);
    if (mSceneMode == 2) { // Night snow caps
        glColor3ub(100, 100, 120);
        glVertex2f(0.0f, 15.0f);
        glColor3ub(80, 80, 95);
        glVertex2f(-1.5f, 12.5f);
        glVertex2f(1.5f, 12.5f);
        glColor3ub(100, 100, 120);
        glVertex2f(14.0f, 12.0f);
        glColor3ub(80, 80, 95);
        glVertex2f(13.0f, 10.5f);
        glVertex2f(15.0f, 10.5f);
    } else { // Day/Dusk snow caps
        glColor3ub(255, 255, 255);
        glVertex2f(0.0f, 15.0f);
        glColor3ub(230, 230, 242);
        glVertex2f(-1.5f, 12.5f);
        glVertex2f(1.5f, 12.5f);
        glColor3ub(255, 255, 255);
        glVertex2f(14.0f, 12.0f);
        glColor3ub(230, 230, 242);
        glVertex2f(13.0f, 10.5f);
        glVertex2f(15.0f, 10.5f);
    }
    glEnd();
    glPopMatrix();
}


void mBuilding(float x, float y, float z, float scale, float r, float g, float b, int m, int n, int o) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(scale, scale, 1.0f);
    glLineWidth(4.5);
    glBegin(GL_LINES);
    glColor3ub(90, 60, 40);
    glVertex2f(-0.3f, 0.8f);
    glVertex2f(-0.3f, -0.5f);
    glVertex2f(-0.3f, -0.5f);
    glVertex2f(0.35f, -0.5f);
    glVertex2f(0.35f, -0.5f);
    glVertex2f(0.35f, 0.8f);
    glVertex2f(0.35f, 0.8f);
    glVertex2f(-0.3f, 0.8f);
    glEnd();
    glBegin(GL_QUADS);
    glColor3ub(r, g, b);
    glVertex2f(-0.3f, 0.8f);
    glVertex2f(-0.3f, -0.5f);
    glVertex2f(0.35f, -0.5f);
    glVertex2f(0.35f, 0.8f);
    glEnd();
    for (float i = 0.65f; i >= -0.15f; i -= 0.20f) {
        glBegin(GL_QUADS);
        glColor3ub(m, n, o);
        glVertex2f(-0.20f, i);
        glVertex2f(-0.05f, i);
        glVertex2f(-0.05f, i - 0.15f);
        glVertex2f(-0.20f, i - 0.15f);
        glEnd();
        glLineWidth(2.5);
        glBegin(GL_LINE_LOOP);
        glColor3ub(40, 70, 100);
        glVertex2f(-0.20f, i);
        glVertex2f(-0.05f, i);
        glVertex2f(-0.05f, i - 0.15f);
        glVertex2f(-0.20f, i - 0.15f);
        glEnd();
    }
    for (float i = 0.65f; i >= -0.15f; i -= 0.20f) {
        glBegin(GL_QUADS);
        glColor3ub(m, n, o);
        glVertex2f(0.1f, i);
        glVertex2f(0.25f, i);
        glVertex2f(0.25f, i - 0.15f);
        glVertex2f(0.1f, i - 0.15f);
        glEnd();
        glLineWidth(2.5);
        glBegin(GL_LINE_LOOP);
        glColor3ub(40, 70, 100);
        glVertex2f(0.1f, i);
        glVertex2f(0.25f, i);
        glVertex2f(0.25f, i - 0.15f);
        glVertex2f(0.1f, i - 0.15f);
        glEnd();
    }
    glBegin(GL_QUADS);
    glColor3ub(60, 40, 20);
    glVertex2f(-0.1f, -0.25f);
    glVertex2f(0.15f, -0.25f);
    glVertex2f(0.15f, -0.5f);
    glVertex2f(-0.1f, -0.5f);
    glEnd();
    glLineWidth(2.5);
    glBegin(GL_LINE_LOOP);
    glColor3ub(30, 20, 10);
    glVertex2f(-0.1f, -0.25f);
    glVertex2f(0.15f, -0.25f);
    glVertex2f(0.15f, -0.5f);
    glVertex2f(-0.1f, -0.5f);
    glEnd();
    glPopMatrix();
}

void mTree(float x, float y, float z, float scale) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(scale, scale, 1.0f);
    glBegin(GL_QUADS);
    glColor3ub(101, 67, 33);
    glVertex2f(-1.0f, -3.0f);
    glVertex2f(-0.5f, -3.0f);
    glVertex2f(-0.5f, 1.5f);
    glVertex2f(-1.0f, 1.5f);
    glEnd();
    float swayOffset = sin(mLeafSway) * 0.2f;
    for (float i = 0; i < 5; i += 1.5) {
        int shade = 80 + (int)(i * 8);
        glBegin(GL_TRIANGLES);
        glColor3ub(34, shade, 34);
        glVertex2f(-2.5f + swayOffset, 1.5f + i);
        glVertex2f(1.0f + swayOffset, 1.5f + i);
        glVertex2f(-0.6f + swayOffset * 0.5f, 4.6f + i);
        glEnd();
    }
    glPopMatrix();
}

void mDrawTajMahal(float x, float y, float z, float scaleX, float scaleY) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(scaleX, scaleY, 1.0f);

    bool isNight = (mSceneMode == 2);
    glColor3ub(isNight ? 80:200, isNight ? 72:182, isNight ? 66:166);
    glBegin(GL_QUADS);
    glVertex2f(-11.9f, -1.1f);
    glVertex2f(11.9f, -1.1f);
    glVertex2f(11.9f, 0.0f);
    glVertex2f(-11.9f, 0.0f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(-10.2f, 0.0f);
    glVertex2f(-9.35f, 0.0f);
    glVertex2f(-9.35f, 8.8f);
    glVertex2f(-10.2f, 8.8f);
    glEnd();
    glColor3ub(isNight ? 90:234, isNight ? 85:224, isNight ? 80:213);
    glBegin(GL_QUADS);
    glVertex2f(-10.37f, 8.8f);
    glVertex2f(-9.18f, 8.8f);
    glVertex2f(-9.18f, 9.35f);
    glVertex2f(-10.37f, 9.35f);
    glEnd();
    mDrawSemiCircle(-9.775f, 9.35f, 0.765f, 20);
    glColor3ub(isNight ? 75:191, isNight ? 65:169, isNight ? 60:151);
    mDrawSpire(-9.775f, 10.115f, 1.1f);
    glColor3ub(isNight ? 80:200, isNight ? 72:182, isNight ? 66:166);
    glBegin(GL_QUADS);
    glVertex2f(9.35f, 0.0f);
    glVertex2f(10.2f, 0.0f);
    glVertex2f(10.2f, 8.8f);
    glVertex2f(9.35f, 8.8f);
    glEnd();
    glColor3ub(isNight ? 90:234, isNight ? 85:224, isNight ? 80:213);
    glBegin(GL_QUADS);
    glVertex2f(9.18f, 8.8f);
    glVertex2f(10.37f, 8.8f);
    glVertex2f(10.37f, 9.35f);
    glVertex2f(9.18f, 9.35f);
    glEnd();
    mDrawSemiCircle(9.775f, 9.35f, 0.765f, 20);
    glColor3ub(isNight ? 75:191, isNight ? 65:169, isNight ? 60:151);
    mDrawSpire(9.775f, 10.115f, 1.1f);
    glColor3ub(isNight ? 80:200, isNight ? 72:182, isNight ? 66:166);
    glBegin(GL_QUADS);
    glVertex2f(-6.8f, 0.0f);
    glVertex2f(-2.975f, 0.0f);
    glVertex2f(-2.975f, 6.6f);
    glVertex2f(-6.8f, 6.6f);
    glVertex2f(2.975f, 0.0f);
    glVertex2f(6.8f, 0.0f);
    glVertex2f(6.8f, 6.6f);
    glVertex2f(2.975f, 6.6f);
    glEnd();
    glColor3ub(isNight ? 65:165, isNight ? 55:141, isNight ? 50:123);
    glBegin(GL_QUADS);
    glVertex2f(-5.525f, 0.0f);
    glVertex2f(-3.825f, 0.0f);
    glVertex2f(-3.825f, 1.65f);
    glVertex2f(-5.525f, 1.65f);
    glEnd();
    mDrawSemiCircle(-4.675f, 1.65f, 0.85f, 20);
    glBegin(GL_QUADS);
    glVertex2f(-5.525f, 3.3f);
    glVertex2f(-3.825f, 3.3f);
    glVertex2f(-3.825f, 4.4f);
    glVertex2f(-5.525f, 4.4f);
    glEnd();
    mDrawSemiCircle(-4.675f, 4.4f, 0.85f, 20);
    glBegin(GL_QUADS);
    glVertex2f(3.825f, 0.0f);
    glVertex2f(5.525f, 0.0f);
    glVertex2f(5.525f, 1.65f);
    glVertex2f(3.825f, 1.65f);
    glEnd();
    mDrawSemiCircle(4.675f, 1.65f, 0.85f, 20);
    glBegin(GL_QUADS);
    glVertex2f(3.825f, 3.3f);
    glVertex2f(5.525f, 3.3f);
    glVertex2f(5.525f, 4.4f);
    glVertex2f(3.82f, 4.4f);
    glEnd();
    mDrawSemiCircle(4.675f, 4.4f, 0.85f, 20);
    glColor3ub(isNight ? 90:234, isNight ? 85:224, isNight ? 80:213);
    glBegin(GL_QUADS);
    glVertex2f(-3.4f, 0.0f);
    glVertex2f(3.4f, 0.0f);
    glVertex2f(3.4f, 8.25f);
    glVertex2f(-3.4f, 8.25f);
    glEnd();
    glColor3ub(isNight ? 65:165, isNight ? 55:141, isNight ? 50:123);
    glBegin(GL_QUADS);
    glVertex2f(-2.125f, 0.0f);
    glVertex2f(2.125f, 0.0f);
    glVertex2f(2.125f, 4.95f);
    glVertex2f(-2.125f, 4.95f);
    glEnd();
    mDrawSemiCircle(0.0f, 4.95f, 2.125f, 30);
    glColor3ub(isNight ? 80:200, isNight ? 72:182, isNight ? 66:166);
    glBegin(GL_QUADS);
    glVertex2f(-6.8f, 6.6f);
    glVertex2f(-5.95f, 6.6f);
    glVertex2f(-5.95f, 7.7f);
    glVertex2f(-6.8f, 7.7f);
    glVertex2f(5.95f, 6.6f);
    glVertex2f(6.8f, 6.6f);
    glVertex2f(6.8f, 7.7f);
    glVertex2f(5.95f, 7.7f);
    glEnd();
    glColor3ub(isNight ? 90:234, isNight ? 85:224, isNight ? 80:213);
    glBegin(GL_QUADS);
    glVertex2f(-5.525f, 6.6f);
    glVertex2f(-3.825f, 6.6f);
    glVertex2f(-3.825f, 7.15f);
    glVertex2f(-5.525f, 7.15f);
    glEnd();
    mDrawSemiCircle(-4.675f, 7.15f, 1.02f, 20);
    glColor3ub(isNight ? 75:191, isNight ? 65:169, isNight ? 60:151);
    mDrawSpire(-4.675f, 8.17f, 1.32f);
    glColor3ub(isNight ? 90:234, isNight ? 85:224, isNight ? 80:213);
    glBegin(GL_QUADS);
    glVertex2f(3.825f, 6.6f);
    glVertex2f(5.525f, 6.6f);
    glVertex2f(5.525f, 7.15f);
    glVertex2f(3.825f, 7.15f);
    glEnd();
    mDrawSemiCircle(4.675f, 7.15f, 1.02f, 20);
    glColor3ub(isNight ? 75:191, isNight ? 65:169, isNight ? 60:151);
    mDrawSpire(4.675f, 8.17f, 1.32f);
    glColor3ub(isNight ? 90:234, isNight ? 85:224, isNight ? 80:213);
    glBegin(GL_QUADS);
    glVertex2f(-3.825f, 8.25f);
    glVertex2f(3.825f, 8.25f);
    glVertex2f(3.825f, 9.35f);
    glVertex2f(-3.825f, 9.35f);
    glEnd();
    mDrawSemiCircle(0.0f, 9.35f, 3.825f, 40);
    glColor3ub(isNight ? 75:191, isNight ? 65:169, isNight ? 60:151);
    mDrawSpire(0.0f, 13.175f, 2.75f);
    glPopMatrix();
}

void mDrawGround(float x, float y, float z){
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glBegin(GL_QUADS);
    if (mSceneMode == 2) { // Night ground colors
        glColor3ub(50, 70, 30);
        glVertex2f(-20.0f, 4.0f);
        glVertex2f( 20.0f, 4.0f);
        glColor3ub(20, 40, 15);
        glVertex2f( 20.0f, -20.0f);
        glVertex2f(-20.0f, -20.0f);
    } else { // Day/Dusk ground colors
        glColor3ub(140, 191, 90);
        glVertex2f(-20.0f, 4.0f);
        glVertex2f( 20.0f, 4.0f);
        glColor3ub(58, 109, 47);
        glVertex2f( 20.0f, -20.0f);
        glVertex2f(-20.0f, -20.0f);
    }
    glEnd();
    glPopMatrix();
}

void mDrawForegroundTree(float x, float y, float z, float scale) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(scale, scale, 1.0f);
    glLineWidth(6);
    glBegin(GL_LINES);
        glColor3ub(125, 82, 54);
        glVertex2f(0.0f, 0.0f);
        glVertex2f(0.0f, 4.15f);
    glEnd();
    float sway1 = sin(mLeafSway) * 0.3f;
    float sway2 = sin(mLeafSway + 0.5f) * 0.4f;
    float sway3 = sin(mLeafSway + 1.0f) * 0.5f;
    glColor3ub(115, 176, 84);
    glBegin(GL_POLYGON);
    glVertex2f(-4.07f + sway1, 2.1f);
    glVertex2f(-2.08f + sway1, 4.02f);
    glVertex2f(0.0f + sway1, 8.93f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(-2.08f + sway1, 4.02f);
    glVertex2f(-1.14f + sway1, 2.1f);
    glVertex2f(0.0f + sway1, 4.15f);
    glVertex2f(0.0f + sway1, 8.93f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0.0f + sway1, 4.15f);
    glVertex2f(1.0f + sway1, 2.1f);
    glVertex2f(1.9f + sway1, 4.02f);
    glVertex2f(0.0f + sway1, 8.93f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(1.9f + sway1, 4.02f);
    glVertex2f(3.77f + sway1, 2.1f);
    glVertex2f(0.0f + sway1, 8.93f);
    glEnd();
    glColor3ub(148, 196, 64);
    glBegin(GL_POLYGON);
    glVertex2f(-3.27f + sway2, 4.75f);
    glVertex2f(-1.78f + sway2, 6.25f);
    glVertex2f(0.0f + sway2, 11.57f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(-1.78f + sway2, 6.25f);
    glVertex2f(-0.96f + sway2, 4.55f);
    glVertex2f(0.0f + sway2, 6.25f);
    glVertex2f(0.0f + sway2, 11.57f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0.0f + sway2, 6.25f);
    glVertex2f(0.67f + sway2, 4.55f);
    glVertex2f(1.55f + sway2, 6.25f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0.0f + sway2, 6.25f);
    glVertex2f(1.55f + sway2, 6.25f);
    glVertex2f(0.0f + sway2, 11.57f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(1.55f + sway2, 6.25f);
    glVertex2f(3.05f + sway2, 4.75f);
    glVertex2f(0.0f + sway2, 11.57f);
    glEnd();
    glColor3ub(191, 222, 84);
    glBegin(GL_POLYGON);
    glVertex2f(-2.1f + sway3, 8.35f);
    glVertex2f(-1.15f + sway3, 9.32f);
    glVertex2f(0.0f + sway3, 13.65f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(-1.15f + sway3, 9.32f);
    glVertex2f(-0.71f + sway3, 8.15f);
    glVertex2f(0.0f + sway3, 9.25f);
    glVertex2f(0.0f + sway3, 13.65f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0.0f + sway3, 9.25f);
    glVertex2f(0.5f + sway3, 8.15f);
    glVertex2f(0.89f + sway3, 9.35f);
    glVertex2f(0.0f + sway3, 13.65f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0.89f + sway3, 9.35f);
    glVertex2f(1.9f + sway3, 8.35f);
    glVertex2f(0.0f + sway3, 13.65f);
    glEnd();
    glPopMatrix();
}

void mDrawFlowerPatch(float x, float y, float scale) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    float sway = sin(mFlowerSway + x) * 0.05f;
    glColor3ub(0, 102, 0);
    glBegin(GL_QUADS);
    glVertex2f(-0.02f, 0.0f);
    glVertex2f(0.02f, 0.0f);
    glVertex2f(-0.05f + sway, 0.25f);
    glVertex2f(-0.1f + sway, 0.25f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(-0.02f, 0.0f);
    glVertex2f(0.02f, 0.0f);
    glVertex2f(0.1f + sway, 0.25f);
    glVertex2f(0.05f + sway, 0.25f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(-0.02f, 0.0f);
    glVertex2f(0.02f, 0.0f);
    glVertex2f(0.02f + sway, 0.3f);
    glVertex2f(-0.02f + sway, 0.3f);
    glEnd();
    float flowerRadius = 0.08f;
    glColor3ub(255, 51, 0);
    mDrawCircle(-0.075f + sway, 0.25f, flowerRadius, 12);
    glColor3ub(255, 255, 0);
    mDrawCircle(0.075f + sway, 0.25f, flowerRadius, 12);
    glColor3ub(255, 102, 0);
    mDrawCircle(0.0f + sway, 0.3f, flowerRadius, 12);
    glPopMatrix();
}

void mDrawFountain(float x, float y, float z, float scale){
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x,y,z);
    glScalef(scale, scale, 1.0f);

    // Fountain Base
    glColor3ub(51, 51, 64);
    glBegin(GL_QUADS);
    glVertex2f(-1.5f, -2.0f);
    glVertex2f(1.5f, -2.0f);
    glVertex2f(1.7f, -2.5f);
    glVertex2f(-1.7f, -2.5f);
    glEnd();
    glColor3ub(64, 64, 77);
    glBegin(GL_QUADS);
    glVertex2f(-1.0f, -1.5f);
    glVertex2f(1.0f, -1.5f);
    glVertex2f(1.2f, -2.0f);
    glVertex2f(-1.2f, -2.0f);
    glEnd();
    glColor3ub(89, 89, 102);
    glBegin(GL_QUADS);
    glVertex2f(-0.7f, -1.0f);
    glVertex2f(0.7f, -1.0f);
    glVertex2f(0.9f, -1.5f);
    glVertex2f(-0.9f, -1.5f);
    glEnd();

    // Animated Water
    if (mIsFountainOn) {
        glColor4ub(204, 230, 255, 153);
        glLineWidth(2.0f);
        for (int i=0; i < 20; i++){
            float angle = (i/20.0f) * 2.0f * PI;
            float height = 2.0f + sin(mWaterAnim + i*0.5f) * 0.5f;
            glBegin(GL_LINE_STRIP);
            for(float j=0; j <=1.0; j+=0.1f){
                float arc_x = cos(angle) * j * 1.5f;
                float arc_y = -1.0f + height*j - (height-1.0f)*j*j;
                glVertex2f(arc_x, arc_y);
            }
            glEnd();
        }
    }
    glPopMatrix();
}

void mDrawSplashes() {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    for (int i = 0; i < mSplashCount; ++i) {
        if (mSplashActive[i]) {
            glColor4ub(204, 230, 255, (GLubyte)(mSplashAlpha[i] * 255));
            glBegin(GL_LINE_LOOP);
            for (int j = 0; j < 16; ++j) {
                float angle = 2.0f * PI * j / 16;
                glVertex2f(mSplashX[i] + cosf(angle) * mSplashRadius[i], mSplashY[i] + sinf(angle) * mSplashRadius[i] * 0.5f);
            }
            glEnd();
        }
    }
    glPopMatrix();
}

void mDrawPondAndBorders(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    float inner_tl_x = -2.0f;
    float inner_tl_y = 2.5f;
    float inner_tr_x = 2.0f;
    float inner_tr_y = 2.5f;
    float inner_bl_x = -5.0f;
    float inner_bl_y = -9.0f;
    float inner_br_x = 5.0f;
    float inner_br_y = -9.0f;
    float outer_offset_top = 0.3f;
    float outer_offset_bottom = 0.8f;
    float height_offset = -0.5f;
    float outer_tl_x = inner_tl_x - outer_offset_top;
    float outer_tr_x = inner_tr_x + outer_offset_top;
    float outer_bl_x = inner_bl_x - outer_offset_bottom;
    float outer_br_x = inner_br_x + outer_offset_bottom;
    glColor3ub(230, 217, 179);
    glBegin(GL_QUADS);
    glVertex2f(inner_tl_x, inner_tl_y);
    glVertex2f(outer_tl_x, inner_tl_y);
    glVertex2f(outer_bl_x, inner_bl_y);
    glVertex2f(inner_bl_x, inner_bl_y);
    glVertex2f(inner_tr_x, inner_tr_y);
    glVertex2f(outer_tr_x, inner_tr_y);
    glVertex2f(outer_br_x, inner_br_y);
    glVertex2f(inner_br_x, inner_br_y);
    glVertex2f(outer_tl_x, inner_tl_y);
    glVertex2f(outer_tr_x, inner_tr_y);
    glVertex2f(inner_tr_x, inner_tr_y);
    glVertex2f(inner_tl_x, inner_tl_y);
    glEnd();
    glColor3ub(179, 166, 128);
    glBegin(GL_QUADS);
    glVertex2f(outer_bl_x, inner_bl_y);
    glVertex2f(outer_br_x, inner_br_y);
    glVertex2f(outer_br_x, inner_br_y + height_offset);
    glVertex2f(outer_bl_x, inner_bl_y + height_offset);
    glEnd();
    glBegin(GL_QUADS);
        glColor4ub(91, 205, 227, 77);
        glVertex2f(inner_tl_x, inner_tl_y);
        glVertex2f(inner_tr_x, inner_tr_y);
        glColor4ub(91, 205, 227, 217);
        glVertex2f(inner_br_x, inner_br_y);
        glVertex2f(inner_bl_x, inner_bl_y);
    glEnd();
    glColor3ub(51, 51, 51);
    glLineWidth(0.10f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(inner_tl_x, inner_tl_y);
    glVertex2f(inner_tr_x, inner_tr_y);
    glVertex2f(inner_br_x, inner_br_y);
    glVertex2f(inner_bl_x, inner_bl_y);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2f(outer_tl_x, inner_tl_y);
    glVertex2f(outer_tr_x, inner_tr_y);
    glVertex2f(outer_br_x, inner_br_y);
    glVertex2f(outer_bl_x, inner_bl_y);
    glEnd();
    glBegin(GL_LINES);
    glVertex2f(outer_bl_x, inner_bl_y + height_offset);
    glVertex2f(outer_br_x, inner_br_y + height_offset);
    glVertex2f(outer_bl_x, inner_bl_y);
    glVertex2f(outer_bl_x, inner_bl_y + height_offset);
    glVertex2f(outer_br_x, inner_br_y);
    glVertex2f(outer_br_x, inner_br_y + height_offset);
    glEnd();
    glLineWidth(1.0f);
    mDrawFountain(0.0, -3.25f, 0.0, 1.0f); // The Fountain in the pond
    mDrawSplashes(); // Water splashes for the fountain
    glPopMatrix();
}

//================================================================================
// Train and Track Functions
//================================================================================

void mCircle(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(2.0f, 2.0f, 1.0f);
    glBegin(GL_POLYGON);
    for(int i=0; i<200; i++) {
        glColor3ub(130, 138, 140);
        float A=(i*2.0f*PI)/200;
        float r=0.2f;
        float wx = r*(float)cos(A);
        float wy = r*(float)sin(A);
        glVertex2f(wx,wy);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for(int i=0; i<200; i++) {
        glColor3ub(90, 92, 97);
        float A=(i*2.0f*PI)/200;
        float r=0.15f;
        float wx = r*(float)cos(A);
        float wy = r*(float)sin(A);
        glVertex2f(wx,wy);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for(int i=0; i<200; i++) {
        glColor3ub(130, 138, 140);
        float A=(i*2.0f*PI)/200;
        float r=0.05f;
        float wx = r*(float)cos(A);
        float wy = r*(float)sin(A);
        glVertex2f(wx,wy);
    }
    glEnd();
    glPopMatrix();
}

void mTrainWindow(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glBegin(GL_POLYGON);
    glColor3ub(44, 48, 51);
    glVertex2f(-11.26f, -13.55f);
    glVertex2f(-9.67f, -13.55f);
    glVertex2f(-9.68f, -14.28f);
    glVertex2f(-11.26f, -14.29f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(64, 69, 71);
    glVertex2f(-11.26f, -14.05f);
    glVertex2f(-10.82f, -13.55f);
    glVertex2f(-10.69f, -13.55f);
    glVertex2f(-11.26f, -14.16f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(64, 69, 71);
    glVertex2f(-10.25f, -13.55f);
    glVertex2f(-10.04f, -13.55f);
    glVertex2f(-10.54f, -14.29f);
    glVertex2f(-10.86f, -14.29f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(64, 69, 71);
    glVertex2f(-10.2f, -14.29f);
    glVertex2f(-9.98f, -14.29f);
    glVertex2f(-9.68f, -13.9f);
    glVertex2f(-9.68f, -13.78f);
    glEnd();
    glPopMatrix();
}

void mTrainWindowLittle(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(0.55f, 0.55f, 1.0f);
    glBegin(GL_POLYGON);
    glColor3ub(44, 48, 51);
    glVertex2f(-11.28f, -13.55f);
    glVertex2f(-9.67f, -13.53f);
    glVertex2f(-9.68f, -14.28f);
    glVertex2f(-11.26f, -14.29f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(64, 69, 71);
    glVertex2f(-11.28f, -14.05f);
    glVertex2f(-10.82f, -13.53f);
    glVertex2f(-10.69f, -13.54f);
    glVertex2f(-11.27f, -14.16f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(64, 69, 71);
    glVertex2f(-10.25f, -13.53f);
    glVertex2f(-10.04f, -13.53f);
    glVertex2f(-10.54f, -14.29f);
    glVertex2f(-10.86f, -14.29f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(64, 69, 71);
    glVertex2f(-10.2f, -14.29f);
    glVertex2f(-9.98f, -14.29f);
    glVertex2f(-9.68f, -13.9f);
    glVertex2f(-9.68f, -13.78f);
    glEnd();
    glPopMatrix();
}
void mTrainDoor(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(0.68f, 1.0f, 1.0f);
    glBegin(GL_POLYGON);
    glColor3ub(204, 204, 214);
    glVertex2f(-5.74f, -14.91f);
    glVertex2f(-4.4f, -14.91f);
    glVertex2f(-4.35f, -16.92f);
    glVertex2f(-5.73f, -16.94f);
    glEnd();
    glLineWidth(3);
    glBegin(GL_LINE_LOOP);
    glColor3ub(69, 69, 76);
    glVertex2f(-5.74f, -14.91f);
    glVertex2f(-4.35f, -14.91f);
    glVertex2f(-4.35f, -16.92f);
    glVertex2f(-5.73f, -16.92f);
    glEnd();
    glBegin(GL_LINES);
    glColor3ub(69, 69, 76);
    glVertex2f(-5.0352f,-14.90373f);
    glVertex2f(-5.04115f,-16.92493f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(51, 56, 61);
    glVertex2f(-5.53f, -15.09f);
    glVertex2f(-5.24f, -15.09f);
    glVertex2f(-5.24f, -15.99f);
    glVertex2f(-5.53f, -15.99f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(51, 56, 61);
    glVertex2f(-4.88f, -15.09f);
    glVertex2f(-4.61f, -15.09f);
    glVertex2f(-4.61f, -15.99f);
    glVertex2f(-4.88f, -15.99f);
    glEnd();
    glPopMatrix();
}
void mCompartment(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    // Connector piece
    glBegin(GL_POLYGON);
    glColor3ub(64, 69, 71);
    glVertex2f(-3.76f, -13.66f);
    glVertex2f(-3.52f, -13.69f);
    glVertex2f(-3.5f, -16.95f);
    glVertex2f(-3.75f, -16.96f);
    glEnd();

    // Wheels
    mCircle(-2.5,-17.7,0); // Compartment Wheel 1
    mCircle(-1.7,-17.7,0); // Compartment Wheel 2
    mCircle(-0.9,-17.7,0); // Compartment Wheel 3
    mCircle(-0.1,-17.7,0); // Compartment Wheel 4
    mCircle(6.5,-17.7,0);  // Compartment Wheel 5
    mCircle(7.3,-17.7,0);  // Compartment Wheel 6
    mCircle(8.1,-17.7,0);  // Compartment Wheel 7
    mCircle(8.9,-17.7,0);  // Compartment Wheel 8

    // Body Panels
    glBegin(GL_POLYGON);
    glColor3ub(204, 82, 71);
    glVertex2f(-3.52f, -13.18f);
    glVertex2f(-3.5f, -17.47f);
    glVertex2f(9.66f, -17.41f);
    glVertex2f(9.66f, -13.14f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(220, 110, 99);
    glVertex2f(-3.52f, -13.18f);
    glVertex2f(-3.52f, -13.69f);
    glVertex2f(9.67f, -13.62f);
    glVertex2f(9.66f, -13.14f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(128, 138, 140);
    glVertex2f(9.66437f,-14.51572f);
    glVertex2f(9.66f, -15.17f);
    glVertex2f(-3.49f, -15.21f);
    glVertex2f(-3.51f, -14.57f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(204, 204, 214);
    glVertex2f(-3.51f, -14.66f);
    glVertex2f(-3.5f, -14.77f);
    glVertex2f(9.67f, -14.69f);
    glVertex2f(9.66f, -14.59f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(178, 69, 69);
    glVertex2f(9.68f, -16.91f);
    glVertex2f(9.68f, -17.19f);
    glVertex2f(-3.5f, -17.24f);
    glVertex2f(-3.5f, -16.95f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(51, 51, 51);
    glVertex2f(9.68f, -17.19f);
    glVertex2f(9.66f, -17.41f);
    glVertex2f(-3.5f, -17.47f);
    glVertex2f(-3.5f, -17.24f);
    glEnd();

    // Doors
    mTrainDoor(1,0,0);      // Compartment Door 1 (Left)
    mTrainDoor(12.3,0,0);   // Compartment Door 2 (Right)

    // Windows
    mTrainWindow(9.5,0,0);       // Upper Window 1
    mTrainWindow(11.5,0,0);      // Upper Window 2
    mTrainWindow(13.5,0,0);      // Upper Window 3
    mTrainWindow(15.5,0,0);      // Upper Window 4
    mTrainWindow(17.5,0,0);      // Upper Window 5
    mTrainWindowLittle(4.4,-8.5,0); // Lower Window 1
    mTrainWindowLittle(5.4,-8.5,0); // Lower Window 2
    mTrainWindow(11.5,-2,0);     // Middle Window 1
    mTrainWindow(13.5,-2,0);     // Middle Window 2
    mTrainWindow(15.5,-2,0);     // Middle Window 3
    mTrainWindowLittle(12.3,-8.5,0); // Lower Window 3
    mTrainWindowLittle(13.3,-8.5,0); // Lower Window 4
    glPopMatrix();
}
void mWholeTrain(float x, float y, float z, float scale) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(scale, scale, 1.0f);

    // Engine Wheels
    mCircle(-15.8,-17.7,0); // Engine Wheel 1
    mCircle(-15.0,-17.7,0); // Engine Wheel 2
    mCircle(-14.2,-17.7,0); // Engine Wheel 3
    mCircle(-13.4,-17.7,0); // Engine Wheel 4
    mCircle(-4.5,-17.7,0);  // Engine Wheel 5
    mCircle(-5.3,-17.7,0);  // Engine Wheel 6
    mCircle(-6.1,-17.7,0);  // Engine Wheel 7
    mCircle(-6.9,-17.7,0);  // Engine Wheel 8

    // Engine Body
    glBegin(GL_POLYGON);
    glColor3ub(204, 82, 71);
    glVertex2f(-16.92f, -17.53f);
    glVertex2f(-16.89f, -17.31f);
    glVertex2f(-16.91f, -17.01f);
    glVertex2f(-16.47f, -15.82f);
    glVertex2f(-15.19f, -14.39f);
    glVertex2f(-13.41f, -13.24f);
    glVertex2f(-3.76f, -13.21f);
    glVertex2f(-3.74f, -17.5f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(51, 51, 51);
    glVertex2f(-16.89f, -17.53f);
    glVertex2f(-16.89f, -17.31f);
    glVertex2f(-3.74f, -17.25f);
    glVertex2f(-3.74f, -17.5f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(178, 69, 69);
    glVertex2f(-3.74f, -17.25f);
    glVertex2f(-3.75f, -16.96f);
    glVertex2f(-16.91f, -17.01f);
    glVertex2f(-16.89f, -17.31f);
    glEnd();

    // Engine Front Window
    glBegin(GL_POLYGON);
    glColor3ub(44, 48, 51);
    glVertex2f(-15.19f, -14.39f);
    glVertex2f(-14.03f, -14.42f);
    glVertex2f(-14.03f, -15.81f);
    glVertex2f(-16.47f, -15.81f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(64, 69, 71);
    glVertex2f(-15.06f, -14.38f);
    glVertex2f(-14.77f, -14.39f);
    glVertex2f(-15.8f, -15.78f);
    glVertex2f(-16.33f, -15.78f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(64, 69, 71);
    glVertex2f(-14.33f, -14.4f);
    glVertex2f(-14.12f, -14.4f);
    glVertex2f(-14.93f, -15.77f);
    glVertex2f(-15.34f, -15.78f);
    glEnd();

    // Engine Body Stripes
    glBegin(GL_POLYGON);
    glColor3ub(220, 110, 99);
    glVertex2f(-13.41f, -13.24f);
    glVertex2f(-3.76f, -13.21f);
    glVertex2f(-3.74f, -13.66f);
    glVertex2f(-14.04f, -13.69f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(128, 138, 140);
    glVertex2f(-11.7f, -15.22f);
    glVertex2f(-10.86f, -14.59f);
    glVertex2f(-3.75f, -14.54f);
    glVertex2f(-3.74f, -15.2f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(204, 204, 214);
    glVertex2f(-3.75f, -14.64f);
    glVertex2f(-3.75f, -14.73f);
    glVertex2f(-11.1f, -14.76f);
    glVertex2f(-10.97f, -14.66f);
    glEnd();

    // Engine Side Windows
    mTrainWindow(0.3,0.0,0);
    mTrainWindow(2.3,0.0,0);
    mTrainWindow(4.3,0.0,0);
    mTrainWindow(2.3,-2.0,0);
    mTrainWindow(0.3,-2.0,0);
    mTrainWindowLittle(-0.0,-8.5,0);
    mTrainWindowLittle(-1.0,-8.5,0);

    // Engine Front Door
    glBegin(GL_POLYGON);
    glColor3ub(220, 110, 99);
    glVertex2f(-13.33f, -14.95f);
    glVertex2f(-12.37f, -14.93f);
    glVertex2f(-12.36f, -16.78f);
    glVertex2f(-13.31f, -16.77f);
    glEnd();
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    glColor3ub(154, 77, 69);
    glVertex2f(-13.33f, -14.95f);
    glVertex2f(-12.37f, -14.95f);
    glVertex2f(-12.37f, -16.78f);
    glVertex2f(-13.33f, -16.78f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(44, 48, 51);
    glVertex2f(-13.16f, -15.05f);
    glVertex2f(-12.52f, -15.04f);
    glVertex2f(-12.52f, -15.95f);
    glVertex2f(-13.17f, -15.96f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(64, 69, 71);
    glVertex2f(-12.91f, -15.05f);
    glVertex2f(-12.77f, -15.05f);
    glVertex2f(-13.17f, -15.51f);
    glVertex2f(-13.17f, -15.51f);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(64, 69, 71);
    glVertex2f(-12.52f, -15.1f);
    glVertex2f(-12.52f, -15.37f);
    glVertex2f(-12.75f, -15.95f);
    glVertex2f(-12.93f, -15.95f);
    glEnd();
    mTrainDoor(-1.0,0.0,0); // Engine Side Door

    // Train Compartments
    mCompartment(0,0,0);      // Train Compartment 1
    mCompartment(13.4,0,0);   // Train Compartment 2
    mCompartment(26.8,0,0);   // Train Compartment 3
    mCompartment(40.2,0,0);   // Train Compartment 4
    mCompartment(53.6,0,0);   // Train Compartment 5
    glPopMatrix();
}
void mRailTrack(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glColor3ub(80, 80, 80);
    glBegin(GL_QUADS);
    glVertex2f(-20.0f, -17.0f);
    glVertex2f(20.0f, -17.0f);
    glVertex2f(20.0f, -19.0f);
    glVertex2f(-20.0f, -19.0f);
    glEnd();
    glColor3ub(101, 67, 33);
    for (float i = -20.0f; i < 20.0f; i += 1.5f) {
        glBegin(GL_QUADS);
        glVertex2f(i, -17.5f);
        glVertex2f(i + 0.8f, -17.5f);
        glVertex2f(i + 0.8f, -18.5f);
        glVertex2f(i, -18.5f);
        glEnd();
    }
    glColor3ub(50, 50, 50);
    glBegin(GL_QUADS);
    glVertex2f(-20.0f, -17.4f);
    glVertex2f(20.0f, -17.4f);
    glVertex2f(20.0f, -17.6f);
    glVertex2f(-20.0f, -17.6f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(-20.0f, -18.4f);
    glVertex2f(20.0f, -18.4f);
    glVertex2f(20.0f, -18.6f);
    glVertex2f(-20.0f, -18.6f);
    glEnd();
    glPopMatrix();
}

void mDrawSmoke() {
    for (int i = 0; i < mActiveSmokePuffs; ++i) {
        if (mSmokeActive[i]) {
            glColor4ub(204, 204, 204, (GLubyte)(mSmokeAlpha[i] * 255));
            mDrawCircle(mSmokeX[i], mSmokeY[i], mSmokeRadius[i], 20);
        }
    }
}


void scaledVertex2f(float x, float y) {
    glVertex2f(x * SCALE_X + OFFSET_X, y * SCALE_Y + OFFSET_Y);
}
//ID_41
//Train
void rcircle(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();

    glTranslatef(x, y, z);
    glScalef(2.0f, 2.0f, 1.0f);

   //wheel whole - medium cool gray
	glBegin(GL_POLYGON);
	for(int i=0;i<200;i++)
        {
            glColor3ub(130, 138, 140);
            float pi=3.1416;
            float A=(i*2*pi)/200;
            float r=0.2;
            float x = r * cos(A);
            float y = r * sin(A);
            glVertex2f(x,y );
        }
    glEnd();

    // wheel inner - medium-dark gray
    glBegin(GL_POLYGON);
	for(int i=0;i<200;i++)
        {
            glColor3ub(90, 92, 97);
            float pi=3.1416;
            float A=(i*2*pi)/200;
            float r=0.15;
            float x = r * cos(A);
            float y = r * sin(A);
            glVertex2f(x,y );
        }
    glEnd();

    //wheel inner - medium cool gray
	glBegin(GL_POLYGON);
	for(int i=0;i<200;i++)
        {
            glColor3ub(130, 138, 140);
            float pi=3.1416;
            float A=(i*2*pi)/200;
            float r=0.05;
            float x = r * cos(A);
            float y = r * sin(A);
            glVertex2f(x,y );
        }
    glEnd();
        glPopMatrix();
}
void rTrainWindow(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    //glScalef(17.0f, 17.0f, 1.0f);

    //whole body - off-black
glBegin(GL_POLYGON);
glColor3ub(44, 48, 51); // Base color passed as argument
glVertex2f(-11.26f, -13.55f); // L2
glVertex2f(-9.67f, -13.55f);  // O2
glVertex2f(-9.68f, -14.28f);  // N2
glVertex2f(-11.26f, -14.29f); // M2
glEnd();

// window shades - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-11.26f, -14.05f); // P2
glVertex2f(-10.82f, -13.55f); // S2
glVertex2f(-10.69f, -13.55f); // R2
glVertex2f(-11.26f, -14.16f); // Q2
glEnd();

// window shades - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-10.25f, -13.55f); // U2
glVertex2f(-10.04f, -13.55f); // V2
glVertex2f(-10.54f, -14.29f); // W2
glVertex2f(-10.86f, -14.29f); // T2
glEnd();

// window shades - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-10.2f, -14.29f);  // Z2
glVertex2f(-9.98f, -14.29f);  // A3
glVertex2f(-9.68f, -13.9f);   // B3
glVertex2f(-9.68f, -13.78f);  // C3
glEnd();


        glPopMatrix();
}

void rTrainWindowLittle(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(0.55f, 0.55f, 1.0f);


    //whole body - off-black
glBegin(GL_POLYGON);
glColor3ub(44, 48, 51); // Base color passed as argument
glVertex2f(-11.28f, -13.55f); // L2
glVertex2f(-9.67f, -13.53f);  // O2
glVertex2f(-9.68f, -14.28f);  // N2
glVertex2f(-11.26f, -14.29f); // M2
glEnd();

// window shades - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-11.28f, -14.05f); // P2
glVertex2f(-10.82f, -13.53f); // S2
glVertex2f(-10.69f, -13.54f); // R2
glVertex2f(-11.27f, -14.16f); // Q2
glEnd();

// window shades - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-10.25f, -13.53f); // U2
glVertex2f(-10.04f, -13.53f); // V2
glVertex2f(-10.54f, -14.29f); // W2
glVertex2f(-10.86f, -14.29f); // T2
glEnd();

// window shades - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-10.2f, -14.29f);  // Z2
glVertex2f(-9.98f, -14.29f);  // A3
glVertex2f(-9.68f, -13.9f);   // B3
glVertex2f(-9.68f, -13.78f);  // C3
glEnd();


        glPopMatrix();
}
void rTrainDoor(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(0.68f, 1.0f, 1.0f);

//2ND DOOR Body - light, desaturated blue-gray

glBegin(GL_POLYGON);
glColor3ub(204, 204, 214); // Base color passed as argument
glVertex2f(-5.74f, -14.91f); // U3
glVertex2f(-4.4f, -14.91f);  // V3
glVertex2f(-4.35f, -16.92f); // Z3
glVertex2f(-5.73f, -16.94f); // W3
glEnd();

//2ND DOOR Body outline- dark, muted gray with a very subtle hint of purple or brown

glLineWidth(3);
glBegin(GL_LINE_LOOP);
glColor3ub(69, 69, 76); // Base color passed as argument
glVertex2f(-5.74f, -14.91f); // U3
glVertex2f(-4.35f, -14.91f);  // V3
glVertex2f(-4.35f, -16.92f); // Z3
glVertex2f(-5.73f, -16.92f); // W3
glEnd();

//2ND DOOR MIDDLE - dark, muted gray with a very subtle hint of purple or brown
glLineWidth(3);
glBegin(GL_LINES);
glColor3ub(69, 69, 76);// Base color passed as argument
glVertex2f(-5.0352,-14.90373);  // Q3
glVertex2f(-5.04115,-16.92493);  // R3

glEnd();

//Door window - dark charcoal gray
glBegin(GL_POLYGON);
glColor3ub(51, 56, 61); // Base color passed as argument
glVertex2f(-5.53f, -15.09f);  // C4
glVertex2f(-5.24f, -15.09f); // D4
glVertex2f(-5.24f, -15.99f); // F4
glVertex2f(-5.53f, -15.99f); // E4
glEnd();

//Door window - dark charcoal gray
glBegin(GL_POLYGON);
glColor3ub(51, 56, 61);// Base color passed as argument
glVertex2f(-4.88f, -15.09f); // G4
glVertex2f(-4.61f, -15.09f);   // H4
glVertex2f(-4.61f, -15.99f); // J4
glVertex2f(-4.88f, -15.99f); // I4
glEnd();
        glPopMatrix();
}
void rCompartment(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    //glScalef(17.0f, 17.0f, 1.0f);

    //holding together piece in the middle of two compartment
    glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-3.76f, -13.66f);  // S1
glVertex2f(-3.52f, -13.69f);  // T4
glVertex2f(-3.5f, -16.95f);   // Z4
glVertex2f(-3.75f, -16.96f);  // N1
glEnd();
//second compartment wheels
    rcircle(-2.5,-17.7,0);
    rcircle(-1.7,-17.7,0);
    rcircle(-0.9,-17.7,0);
    rcircle(-0.1,-17.7,0);

    rcircle(6.5,-17.7,0);
    rcircle(7.3,-17.7,0);
    rcircle(8.1,-17.7,0);
    rcircle(8.9,-17.7,0);
//Second compartment - bodyv - red
glBegin(GL_POLYGON);
glColor3ub(204, 82, 71);  // Base color passed as argument
glVertex2f(-3.52f, -13.18f); // S4
glVertex2f(-3.5f, -17.47f);  // B5
glVertex2f(9.66f, -17.41f);  // C5
glVertex2f(9.66f, -13.14f);  // K5
glEnd();

//Second compartment upper part - salmon red
glBegin(GL_POLYGON);
glColor3ub(220, 110, 99); // Base color passed as argument
glVertex2f(-3.52f, -13.18f); // S4
glVertex2f(-3.52f, -13.69f); // T4
glVertex2f(9.67f, -13.62f);  // J5
glVertex2f(9.66f, -13.14f);  // K5
glEnd();

//Second compartment grey streak body - medium gray with a slight blue tint
glBegin(GL_POLYGON);
glColor3ub(128, 138, 140);// Base color passed as argument
glVertex2f(9.66437,-14.51572);  // I5
glVertex2f(9.66f, -15.17f);  // F5
glVertex2f(-3.49f, -15.21f); // L5
glVertex2f(-3.51f, -14.57f); // U4
glEnd();

//Second compartment grey streak middle - lavender gray
glBegin(GL_POLYGON);
glColor3ub(204, 204, 214); // Base color passed as argument
glVertex2f(-3.51f, -14.66f); // V4
glVertex2f(-3.5f, -14.77f);  // W4
glVertex2f(9.67f, -14.69f);  // G5
glVertex2f(9.66f, -14.59f);  // H5
glEnd();

//Second compartment second lowest part - brick red
glBegin(GL_POLYGON);
glColor3ub(178, 69, 69); //  brick red
glVertex2f(9.68f, -16.91f);  // E5
glVertex2f(9.68f, -17.19f);  // D5
glVertex2f(-3.5f, -17.24f);  // A5
glVertex2f(-3.5f, -16.95f);  // Z4
glEnd();

//Second compartment lowest part - gray
glBegin(GL_POLYGON);
glColor3ub(51, 51, 51); // Base color passed as argument
glVertex2f(9.68f, -17.19f);  // D5
glVertex2f(9.66f, -17.41f);  // C5
glVertex2f(-3.5f, -17.47f);  // B5
glVertex2f(-3.5f, -17.24f);  // A5
glEnd();

//Second compartment doors
rTrainDoor(1,0,0);
rTrainDoor(12.3,0,0);

//Second compartment windows upper
rTrainWindow(9.5,0,0);
rTrainWindow(11.5,0,0);
rTrainWindow(13.5,0,0);
rTrainWindow(15.5,0,0);
rTrainWindow(17.5,0,0);

//Second compartment windows lower
rTrainWindowLittle(4.4,-8.5,0);
rTrainWindowLittle(5.4,-8.5,0);
rTrainWindow(11.5,-2,0);
rTrainWindow(13.5,-2,0);
rTrainWindow(15.5,-2,0);
rTrainWindowLittle(12.3,-8.5,0);
rTrainWindowLittle(13.3,-8.5,0);


        glPopMatrix();
}

//sId1
void rWholeTrain(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move, 0.0f, 0.0f);
    glTranslatef(x, y, z);
    //glScalef(17.0f, 17.0f, 1.0f);

    rcircle(-15.8,-17.7,0);
    rcircle(-15.0,-17.7,0);
    rcircle(-14.2,-17.7,0);
    rcircle(-13.4,-17.7,0);

    rcircle(-4.5,-17.7,0);
    rcircle(-5.3,-17.7,0);
    rcircle(-6.1,-17.7,0);
    rcircle(-6.9,-17.7,0);


    // Train body - red
glBegin(GL_POLYGON);
glColor3ub(204, 82, 71); // Base color passed as argument
glVertex2f(-16.92f, -17.53f); // F1
glVertex2f(-16.89f, -17.31f); // G1
glVertex2f(-16.91f, -17.01f); // H1
glVertex2f(-16.47f, -15.82f); // I1
glVertex2f(-15.19f, -14.39f); // J1
glVertex2f(-13.41f, -13.24f); // K1
glVertex2f(-3.76f, -13.21f);  // L1
glVertex2f(-3.74f, -17.5f);   // M1
glEnd();

//Lowest part grey
glBegin(GL_POLYGON);
glColor3ub(51, 51, 51); // Base color passed as argument
glVertex2f(-16.89f, -17.53f); // F1
glVertex2f(-16.89f, -17.31f); // G1
glVertex2f(-3.74f, -17.25f);  // O1
glVertex2f(-3.74f, -17.5f);   // M1
glEnd();

//2nd lowest part - brick red
glBegin(GL_POLYGON);
glColor3ub(178, 69, 69); // Base color passed as argument
glVertex2f(-3.74f, -17.25f);  // O1
glVertex2f(-3.75f, -16.96f);  // N1
glVertex2f(-16.91f, -17.01f); // H1
glVertex2f(-16.89f, -17.31f); // G1
glEnd();

//train front window body - off-black
glBegin(GL_POLYGON);
glColor3ub(44, 48, 51); // Base color passed as argument
glVertex2f(-15.19f, -14.39f); // J1
glVertex2f(-14.03f, -14.42f); // P1
glVertex2f(-14.03f, -15.81f); // Q1
glVertex2f(-16.47f, -15.81f); // I1
glEnd();

//train front window shade - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-15.06f, -14.38f); // T1
glVertex2f(-14.77f, -14.39f); // U1
glVertex2f(-15.8f, -15.8f);   // W1
glVertex2f(-16.33f, -15.78f); // V1
glEnd();

//train front window shade - dark slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-14.33f, -14.4f); // Z1
glVertex2f(-14.12f, -14.4f); // A2
glVertex2f(-14.93f, -15.77f); // C2
glVertex2f(-15.34f, -15.78f); // B2
glEnd();

// train upper shade - salmon pink
glBegin(GL_POLYGON);
glColor3ub(220, 110, 99); // Base color passed as argument
glVertex2f(-13.41f, -13.24f); // K1
glVertex2f(-3.76f, -13.21f);  // L1
glVertex2f(-3.74f, -13.66f);  // S1
glVertex2f(-14.04f, -13.69f); // R1
glEnd();

//grey streak in front - medium gray with a slight blue tint
glBegin(GL_POLYGON);
glColor3ub(128, 138, 140);// Base color passed as argument
glVertex2f(-11.7f, -15.22f);   // D2
glVertex2f(-10.86f, -14.59f);  // E2
glVertex2f(-3.75f, -14.54f);   // F2
glVertex2f(-3.74f, -15.2f);    // G2
glEnd();

//middle light grey streak in front - lavender gray
glBegin(GL_POLYGON);
glColor3ub(204, 204, 214); // Base color passed as argument
glVertex2f(-3.75f, -14.64f);   // H2
glVertex2f(-3.75f, -14.73f);   // I2
glVertex2f(-11.1f, -14.76f);   // J2
glVertex2f(-10.97f, -14.66f);  // K2
glEnd();

//Windows
rTrainWindow(0.3,0.0,0);
rTrainWindow(2.3,0.0,0);
rTrainWindow(4.3,0.0,0);
rTrainWindow(2.3,-2.0,0);
rTrainWindow(0.3,-2.0,0);
rTrainWindowLittle(-0.0,-8.5,0);
rTrainWindowLittle(-1.0,-8.5,0);


//  front door body - salmon pink
glBegin(GL_POLYGON);
glColor3ub(220, 110, 99); // Base color passed as argument
glVertex2f(-13.33f, -14.95f); // E3
glVertex2f(-12.37f, -14.93f); // F3
glVertex2f(-12.36f, -16.78f); // G3
glVertex2f(-13.31f, -16.77f); // H3
glEnd();

//  front door body outline - reddish-brown
glLineWidth(2);
glBegin(GL_LINE_LOOP);
glColor3ub(154, 77, 69); // Base color passed as argument
glVertex2f(-13.33f, -14.95f); // E3
glVertex2f(-12.37f, -14.95f); // F3
glVertex2f(-12.37f, -16.78f); // G3
glVertex2f(-13.33f, -16.78f); // H3
glEnd();


//  front door glass - off black
glBegin(GL_POLYGON);
glColor3ub(44, 48, 51); // Base color passed as argument
glVertex2f(-13.16f, -15.05f); // I3
glVertex2f(-12.52f, -15.04f); // J3
glVertex2f(-12.52f, -15.95f); // L3
glVertex2f(-13.17f, -15.96f); // K3
glEnd();

// front door glass shade - slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-12.91f, -15.05f); // M3
glVertex2f(-12.77f, -15.05f); // N3
glVertex2f(-13.17f, -15.51f); // P3
glVertex2f(-13.17f, -15.51f); // O3
glEnd();

//  front door glass shade - slate gray
glBegin(GL_POLYGON);
glColor3ub(64, 69, 71); // Base color passed as argument
glVertex2f(-12.52f, -15.1f);  // Q3
glVertex2f(-12.52f, -15.37f);  // R3
glVertex2f(-12.75f, -15.95f); // T3
glVertex2f(-12.93f, -15.95f); // S3
glEnd();


rTrainDoor(-1.0,0.0,0);


rCompartment(0,0,0);
rCompartment(13.4,0,0);
rCompartment(26.8,0,0);
rCompartment(40.2,0,0);
rCompartment(53.6,0,0);

    glPopMatrix();
}
//ID_42
void rRailTrack(float x, float y, float z) {
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(x, y, z);
    //glScalef(22.0f, 22.0f, 1.0f);

int numSegments = 40; // Number of rail ties
float xOffset = 1.0f; // Distance between each tie

for (int i = 0; i < numSegments; ++i) {
    float dx = i * xOffset; // Offset for this segment

    // Brown part front - russet
    glBegin(GL_POLYGON);
    glColor3ub(126, 80, 55);
    glVertex2f(-10.3f + dx, -18.28f);   // R5
    glVertex2f(-10.1f + dx, -18.28f);   // S5
    glVertex2f(-10.09f + dx, -18.35f);  // U5
    glVertex2f(-10.3f + dx, -18.35f);   // T5
    glEnd();

    // Brown part front outline - black
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glColor3ub(0, 0, 0);
    glVertex2f(-10.3f + dx, -18.28f);   // R5
    glVertex2f(-10.1f + dx, -18.28f);   // S5
    glVertex2f(-10.09f + dx, -18.35f);  // U5
    glVertex2f(-10.3f + dx, -18.35f);   // T5
    glEnd();

    // Brown part upper - russet
    glBegin(GL_POLYGON);
    glColor3ub(126, 80, 55);
    glVertex2f(-10.3f + dx, -18.28f);   // R5
    glVertex2f(-9.83f + dx, -17.48f);   // V5
    glVertex2f(-9.66f + dx, -17.48f);   // W5
    glVertex2f(-10.1f + dx, -18.28f);   // S5
    glEnd();

    // Brown part upper outline - black
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glColor3ub(0, 0, 0);
    glVertex2f(-10.3f + dx, -18.28f);   // R5
    glVertex2f(-9.83f + dx, -17.48f);   // V5
    glVertex2f(-9.66f + dx, -17.48f);   // W5
    glVertex2f(-10.1f + dx, -18.28f);   // S5
    glEnd();

    // Brown part side - russet
    glBegin(GL_POLYGON);
    glColor3ub(126, 80, 55);
    glVertex2f(-10.1f + dx, -18.28f);   // S5
    glVertex2f(-10.09f + dx, -18.35f);  // U5
    glVertex2f(-9.64f + dx, -17.56f);   // Z5
    glVertex2f(-9.66f + dx, -17.48f);   // W5
    glEnd();

    // Brown part side outline - black
    glLineWidth(1);
    glBegin(GL_LINE_LOOP);
    glColor3ub(0, 0, 0);
    glVertex2f(-10.1f + dx, -18.28f);   // S5
    glVertex2f(-10.09f + dx, -18.35f);  // U5
    glVertex2f(-9.64f + dx, -17.56f);   // Z5
    glVertex2f(-9.66f + dx, -17.48f);   // W5
    glEnd();

    // Black points on two part
    glPointSize(4);
    glBegin(GL_POINTS);
    glColor3ub(0,0,0);
    glVertex2f(-10.18f + dx, -18.24f);  // E6
    glVertex2f(-9.76f + dx, -17.53f);   // D6
    glEnd();
}
// Calculate the start and end x positions for the rails
float railStartX = -10.6f; // Slightly before the first tie
float railEndX   = railStartX + (numSegments - 1) * xOffset + 1.2f; // Slightly after the last tie

// Y positions for the two rails (adjust as needed for your drawing)
float leftRailY1 = -18.00f; // Top edge of left rail
float leftRailY2 = -18.18f; // Bottom edge of left rail

float rightRailY1 = -17.48f; // Top edge of right rail
float rightRailY2 = -17.56f; // Bottom edge of right rail

// LEFT RAIL (grey)
glBegin(GL_POLYGON);
glColor3ub(112, 107, 108);
glVertex2f(railStartX, leftRailY1);
glVertex2f(railEndX,   leftRailY1);
glVertex2f(railEndX,   leftRailY2);
glVertex2f(railStartX, leftRailY2);
glEnd();

// LEFT RAIL OUTLINE (black)
glLineWidth(2);
glBegin(GL_LINE_LOOP);
glColor3ub(0, 0, 0);
glVertex2f(railStartX, leftRailY1);
glVertex2f(railEndX,   leftRailY1);
glVertex2f(railEndX,   leftRailY2);
glVertex2f(railStartX, leftRailY2);
glEnd();

// RIGHT RAIL (grey)
glBegin(GL_POLYGON);
glColor3ub(112, 107, 108);
glVertex2f(railStartX, rightRailY1);
glVertex2f(railEndX,   rightRailY1);
glVertex2f(railEndX,   rightRailY2);
glVertex2f(railStartX, rightRailY2);
glEnd();

// RIGHT RAIL OUTLINE (black)
glLineWidth(2);
glBegin(GL_LINE_LOOP);
glColor3ub(0, 0, 0);
glVertex2f(railStartX, rightRailY1);
glVertex2f(railEndX,   rightRailY1);
glVertex2f(railEndX,   rightRailY2);
glVertex2f(railStartX, rightRailY2);
glEnd();


        glPopMatrix();
}
//Train Moving
void rupdate(int value) {
    if (rtrainMoving) {
        _move -= rtrainSpeed;
    }
     if (_move < -130.0f) { // Adjust this value based on your scene's width
        _move = 20.0f;
    }


    glutPostRedisplay();
    glutTimerFunc(20, rupdate, 0);
}
void drawScaledCircle(float cx, float cy, float r, int segments = 360) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < segments; i++) {
        float theta = 2.0f * 3.1416f * float(i) / float(segments);
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        scaledVertex2f(cx + x, cy + y);
    }
    glEnd();
}
//ID_43
//Sky
void rdrawSky()
{
     if (!isNight) {
    glColor3f(0.678f, 0.847f, 0.902f); }
    else {
        glColor3f(0.05f, 0.05f, 0.2f);
    }
    glBegin(GL_QUADS);
    scaledVertex2f(0, 0); scaledVertex2f(1500, 0);
    scaledVertex2f(1500, 1000); scaledVertex2f(0, 1000);
    glEnd();
}
////ID_44,//ID_45(moon)
//Sun
void rdrawSun() {
    if (!isNight) {
        glColor3f(1.0f, 1.0f, 0.6f);
        drawScaledCircle(850, 900, 40);
    } else {
        glColor3f(0.8f, 0.8f, 0.9f);
        drawScaledCircle(850, 900, 30);
    }
}
//ID_46
//Cloud
void rdrawCloud(float cx, float cy, float r) {
    if (!isNight) {
        glColor3f(1.0f, 1.0f, 1.0f);
        drawScaledCircle(cx, cy, r);
        drawScaledCircle(cx + r * 1.2f, cy, r * 0.8f);
        drawScaledCircle(cx - r * 1.2f, cy, r * 0.8f);
        drawScaledCircle(cx, cy + r * 0.8f, r * 0.8f);
        drawScaledCircle(cx, cy - r * 0.8f, r * 0.8f);
   }
}
//ID_47
//Stars
void rdrawStars() {
    if (isNight) {
        glColor3f(1.0f, 1.0f, 1.0f);
        glPointSize(3.0f);
        glBegin(GL_POINTS);
        scaledVertex2f(100, 900);
        scaledVertex2f(200, 850);
        scaledVertex2f(300, 950);
        scaledVertex2f(400, 880);
        scaledVertex2f(500, 920);
        scaledVertex2f(600, 870);
        scaledVertex2f(700, 940);
        scaledVertex2f(800, 890);
        scaledVertex2f(1100, 910);
        scaledVertex2f(1200, 860);
        glEnd();
    }
}
//ID_49
//Castle
void rdrawCastle(float x, float y) {
    glPushMatrix();
    glTranslatef(x * SCALE_X + OFFSET_X, y * SCALE_Y + OFFSET_Y, 0);
    glScalef(SCALE_X, SCALE_Y, 1.0f);

    glColor3f(isNight ? 0.6f : 0.9f, isNight ? 0.6f : 0.9f, isNight ? 0.6f : 0.9f);
    glBegin(GL_QUADS);
    glVertex2f(-150, 0); glVertex2f(150, 0);
    glVertex2f(150, 150); glVertex2f(-150, 150);
    glEnd();

    glColor3f(isNight ? 0.5f : 0.75f, isNight ? 0.5f : 0.75f, isNight ? 0.5f : 0.75f);
    for (int i = -150; i <= 120; i += 30) {
        glBegin(GL_QUADS);
        glVertex2f(i, 150); glVertex2f(i + 20, 150);
        glVertex2f(i + 20, 170); glVertex2f(i, 170);
        glEnd();
    }

    glColor3f(isNight ? 0.55f : 0.85f, isNight ? 0.55f : 0.85f, isNight ? 0.55f : 0.85f);
    glBegin(GL_QUADS);
    glVertex2f(-60, 150); glVertex2f(60, 150);
    glVertex2f(60, 250); glVertex2f(-60, 250);
    glEnd();

    glColor3f(isNight ? 0.5f : 0.7f, isNight ? 0.05f : 0.1f, isNight ? 0.05f : 0.1f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-80, 250);
    glVertex2f(80, 250);
    glVertex2f(0, 350);
    glEnd();

    glColor3f(isNight ? 0.4f : 0.6f, isNight ? 0.2f : 0.4f, isNight ? 0.1f : 0.2f);
    glBegin(GL_POLYGON);
    glVertex2f(-30, 0);
    glVertex2f(30, 0);
    glVertex2f(30, 80);
    glVertex2f(-30, 80);
    glEnd();

    float towerX[] = {-170, -120, 120, 170};
    for (int i = 0; i < 4; i++) {
        float cx = towerX[i];
        glColor3f(isNight ? 0.55f : 0.85f, isNight ? 0.55f : 0.85f, isNight ? 0.55f : 0.85f);
        glBegin(GL_QUADS);
        glVertex2f(cx - 20, 0);
        glVertex2f(cx + 20, 0);
        glVertex2f(cx + 20, 140);
        glVertex2f(cx - 20, 140);
        glEnd();

        glColor3f(isNight ? 0.5f : 0.7f, isNight ? 0.05f : 0.1f, isNight ? 0.05f : 0.1f);
        glBegin(GL_TRIANGLES);
        glVertex2f(cx - 25, 140);
        glVertex2f(cx + 25, 140);
        glVertex2f(cx, 190);
        glEnd();
    }

    // Window color: Use glColor3f(1.0f, 0.9f, 0.7f) for night, white for day
    glColor3f(isNight ? 1.0f : 1.0f, isNight ? 0.9f : 1.0f, isNight ? 0.7f : 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-20, 170);
    glVertex2f(20, 170);
    glVertex2f(20, 220);
    glVertex2f(-20, 220);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(-80, 40);
    glVertex2f(-40, 40);
    glVertex2f(-40, 90);
    glVertex2f(-80, 90);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(40, 40);
    glVertex2f(80, 40);
    glVertex2f(80, 90);
    glVertex2f(40, 90);
    glEnd();

    glColor3f(isNight ? 0.7f : 1.0f, isNight ? 0.1f : 0.2f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0, 380);
    glVertex2f(0, 410);
    glVertex2f(35, 395);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(0, 350);
    glVertex2f(0, 380);
    glEnd();

    glPopMatrix();
}

//ID_48
//Mountain

void rdrawMountains() {
    glColor3f(isNight ? 0.1f : 0.2f, isNight ? 0.3f : 0.6f, isNight ? 0.25f : 0.5f);
    glBegin(GL_POLYGON);
    scaledVertex2f(-50, 550); scaledVertex2f(100, 850); scaledVertex2f(250, 550);
    glEnd();

    glColor3f(isNight ? 0.1f : 0.2f, isNight ? 0.25f : 0.5f, isNight ? 0.2f : 0.4f);
    glBegin(GL_POLYGON);
    scaledVertex2f(0, 550); scaledVertex2f(50, 650); scaledVertex2f(100, 750);
    scaledVertex2f(150, 650); scaledVertex2f(200, 550);
    glEnd();

    glColor3f(isNight ? 0.1f : 0.2f, isNight ? 0.3f : 0.6f, isNight ? 0.25f : 0.5f);
    glBegin(GL_POLYGON);
    scaledVertex2f(150, 550); scaledVertex2f(200, 650); scaledVertex2f(320, 770);
    scaledVertex2f(380, 850); scaledVertex2f(500, 650); scaledVertex2f(550, 730);
    scaledVertex2f(650, 650); scaledVertex2f(750, 550);
    glEnd();

    glColor3f(isNight ? 0.15f : 0.3f, isNight ? 0.375f : 0.75f, isNight ? 0.3f : 0.6f);
    glBegin(GL_POLYGON);
    scaledVertex2f(220, 550); scaledVertex2f(260, 600); scaledVertex2f(320, 700);
    scaledVertex2f(400, 770); scaledVertex2f(480, 650); scaledVertex2f(530, 620);
    scaledVertex2f(590, 550);
    glEnd();
}
//ID_417
//Stone And LightHouse

void rdrawStoneLighthouseLand() {
    // Lighthouse Base
    glColor3f(isNight ? 0.3f : 0.6f, isNight ? 0.3f : 0.6f, isNight ? 0.3f : 0.6f);
    glBegin(GL_QUADS);
    scaledVertex2f(1260, 650); scaledVertex2f(1340, 650);
    scaledVertex2f(1340, 670); scaledVertex2f(1260, 670);
    glEnd();

    // Lighthouse Body
    glColor3f(isNight ? 0.6f : 0.9f, isNight ? 0.6f : 0.9f, isNight ? 0.6f : 0.9f);
    glBegin(GL_QUADS);
    scaledVertex2f(1270, 670); scaledVertex2f(1330, 670);
    scaledVertex2f(1330, 750); scaledVertex2f(1270, 750);
    glEnd();

    // Lighthouse Side Extensions
    glBegin(GL_QUADS);
    scaledVertex2f(1270, 750); scaledVertex2f(1275, 750);
    scaledVertex2f(1275, 780); scaledVertex2f(1270, 780);
    glEnd();

    glBegin(GL_QUADS);
    scaledVertex2f(1325, 750); scaledVertex2f(1330, 750);
    scaledVertex2f(1330, 780); scaledVertex2f(1325, 780);
    glEnd();

    // Lighthouse Top
    glColor3f(isNight ? 0.35f : 0.55f, isNight ? 0.17f : 0.27f, isNight ? 0.04f : 0.07f);
    glBegin(GL_QUADS);
    scaledVertex2f(1290, 750); scaledVertex2f(1310, 750);
    scaledVertex2f(1310, 755); scaledVertex2f(1290, 755);
    glEnd();

    // Lighthouse Light Circle
    glPushMatrix();
    glTranslatef(1300 * SCALE_X + OFFSET_X, 762 * SCALE_Y + OFFSET_Y, 0);
    glBegin(GL_POLYGON);
    glColor3f(isNight ? 1.0f : 1.0f, isNight ? 1.0f : 0.9f, isNight ? 0.8f : 0.7f);
    /*if(isNight) glColor3f(1.0f, 0.9f, 0.7f);
            else glColor3f(1.0f, 1.0f, 1.0f);*/

                for(int j=0;j<360;j++){
                    float pi=3.1416;
                    float A=(j*2*pi)/180;
                    float r=0.5;
                    float x = r * cos(A);
                    float y = r * sin(A);
                    glVertex2f(x,y);
                }
                glEnd();
    glPopMatrix();
    // Lighthouse Beam (visible only at night)
    if (isNight) {
        glColor4f(1.0f, 1.0f, 0.8f, 0.3f);
        glBegin(GL_TRIANGLES);
        scaledVertex2f(1300, 762);
        scaledVertex2f(1500, 850);
        scaledVertex2f(1500, 670);
        glEnd();
    }

    // Lighthouse Roof Triangle
    glColor3f(isNight ? 0.15f : 0.25f, isNight ? 0.15f : 0.25f, isNight ? 0.15f : 0.25f);
    glBegin(GL_TRIANGLES);
    scaledVertex2f(1260, 780); scaledVertex2f(1300, 820); scaledVertex2f(1340, 780);
    glEnd();

    //ID_412
    // Stone Base Polygon
    glColor3f(isNight ? 0.1f : 0.2f, isNight ? 0.05f : 0.1f, isNight ? 0.05f : 0.1f);
    glBegin(GL_POLYGON);
    scaledVertex2f(1090, 550); scaledVertex2f(1090, 570);
    scaledVertex2f(1250, 650); scaledVertex2f(1350, 650);
    scaledVertex2f(1500, 570); scaledVertex2f(1500, 550);
    glEnd();

    // Land Sand Layer
    glColor3f(isNight ? 0.64f : 0.94f, isNight ? 0.57f : 0.87f, isNight ? 0.43f : 0.73f);
    glBegin(GL_QUADS);
    scaledVertex2f(0, 450); scaledVertex2f(1500, 450);
    scaledVertex2f(1500, 380); scaledVertex2f(0, 380);
    glEnd();

    // Land Stone Layer
    glColor3f(isNight ? 0.55f : 0.85f, isNight ? 0.25f : 0.45f, isNight ? 0.15f : 0.25f);
    glBegin(GL_QUADS);
    scaledVertex2f(0, 450); scaledVertex2f(1500, 450);
    scaledVertex2f(1500, 470); scaledVertex2f(0, 470);
    glEnd();

    //ID_413
    // Grass Layer
    glColor3f(isNight ? 0.0f : 0.0f, isNight ? 0.373f : 0.573f, isNight ? 0.361f : 0.561f);
    glBegin(GL_QUADS);
    scaledVertex2f(0, 470); scaledVertex2f(1500, 470);
    scaledVertex2f(1500, 550); scaledVertex2f(0, 550);
    glEnd();

    //ID_414
    // Bushes
    int bush = 0;
    for (int i = 0; i < 30; i++) {
        glColor3f(isNight ? 0.180f : 0.380f, isNight ? 0.588f : 0.788f, isNight ? 0.133f : 0.333f);
        glBegin(GL_TRIANGLES);
        scaledVertex2f(bush + 0, 470); scaledVertex2f(bush + 50, 470); scaledVertex2f(bush + 25, 490);
        scaledVertex2f(bush + 0, 475); scaledVertex2f(bush + 50, 475); scaledVertex2f(bush + 25, 495);
        scaledVertex2f(bush + 0, 480); scaledVertex2f(bush + 50, 480); scaledVertex2f(bush + 25, 500);
        scaledVertex2f(bush + 0, 485); scaledVertex2f(bush + 50, 485); scaledVertex2f(bush + 25, 500);
        glEnd();
        bush += 50;
    }
}

//Speedboat and Water
void rdrawWaterAndSpeedboat() {
    //ID_410
    // Draw water
    glBegin(GL_QUADS);
    glColor3f(isNight ? 0.0f : 0.0f, isNight ? 0.3f : 0.5f, isNight ? 0.5f : 0.7f);
    scaledVertex2f(0, 380); scaledVertex2f(1500, 380);
    scaledVertex2f(1500, 0); scaledVertex2f(0, 0);
    glEnd();

    // Push matrix to apply translation for speedboat
    glPushMatrix();
    glTranslatef(rboatX * SCALE_X, 0, 0); // Translate based on boatX

    //ID_415
    // Speedboat body
    glBegin(GL_QUADS);
    glColor3f(isNight ? 0.2f : 0.3f, isNight ? 0.2f : 0.3f, isNight ? 0.2f : 0.3f);
    scaledVertex2f(0, 200); scaledVertex2f(-50, 250);
    scaledVertex2f(250, 250); scaledVertex2f(150, 200);
    glEnd();

    // Upper part
    glBegin(GL_QUADS);
    glColor3f(isNight ? 0.6f : 0.9f, isNight ? 0.6f : 0.9f, isNight ? 0.5f : 0.8f);
    scaledVertex2f(0, 250); scaledVertex2f(100, 250);
    scaledVertex2f(100, 270); scaledVertex2f(0, 270);
    glEnd();

    // Window area
    glBegin(GL_QUADS);
    glColor3f(isNight ? 0.2f : 0.4f, isNight ? 0.4f : 0.6f, isNight ? 0.6f : 0.8f);
    scaledVertex2f(10, 250); scaledVertex2f(90, 250);
    scaledVertex2f(90, 265); scaledVertex2f(10, 265);
    glEnd();

    // Windows
    blx = 0;
    for(int i = 0; i < 6; i++) {
        glBegin(GL_QUADS);
        glColor3f(isNight ? 0.55f : 0.75f, isNight ? 0.55f : 0.75f, isNight ? 0.55f : 0.75f);
        scaledVertex2f(blx + 0, 220); scaledVertex2f(blx + 20, 220);
        scaledVertex2f(blx + 20, 240); scaledVertex2f(blx + 0, 240);
        glEnd();
        blx += 30;
    }

    // Mast
    glBegin(GL_QUADS);
    glColor3f(isNight ? 0.2f : 0.4f, isNight ? 0.3f : 0.5f, isNight ? 0.6f : 0.8f);
    scaledVertex2f(100, 250); scaledVertex2f(105, 250);
    scaledVertex2f(105, 320); scaledVertex2f(100, 320);
    glEnd();

    // Triangle part
    if (isNight) {
        glBegin(GL_TRIANGLES);
        glColor3f(isNight ? 0.55f : 0.75f, isNight ? 0.55f : 0.75f, isNight ? 0.55f : 0.75f);
        scaledVertex2f(105, 320); scaledVertex2f(170, 250); scaledVertex2f(240, 250);
        glEnd();
    }

    glPopMatrix();
}
//ID_416
//Ship
void rdrawShip() {
    glPushMatrix();
    glScalef(SCALE_X, SCALE_Y, 1.0f);
    glTranslatef(0, -500, 0);  // Adjust Y-position downward

    glBegin(GL_POLYGON);
    glColor3f(0.55f, 0.0f, 0.0f);
    glVertex2f(rship+150,100); glVertex2f(rship+530,100); glVertex2f(rship+500,70);
    glVertex2f(rship+170,70); glVertex2f(rship+150,80);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.9f, 0.9f, 0.9f);
    glVertex2f(rship+100,180); glVertex2f(rship+100,150);
    glVertex2f(rship+150,100); glVertex2f(rship+530,100);
    glVertex2f(rship+610,180);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 0.5f);
    glVertex2f(rship+100,180); glVertex2f(rship+100,170);
    glVertex2f(rship+600,170); glVertex2f(rship+610,180);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.4f, 0.6f, 0.8f);
    glVertex2f(rship+150,165); glVertex2f(rship+540,165);
    glVertex2f(rship+540,150); glVertex2f(rship+150,150);
    glEnd();

    window=0;
    glBegin(GL_QUADS);
    for(int i=0;i<20;i++){
        glColor3f(0.678f, 0.847f, 0.902f);
        glVertex2f(rship+window+160,165);
        glVertex2f(rship+window+170,165);
        glVertex2f(rship+window+170,150);
        glVertex2f(rship+window+160,150);
        window+=20;
    }
    glEnd();

    window=0;
    glBegin(GL_QUADS);
    for(int i=0;i<40;i++){
        glColor3f(0.1f, 0.1f, 0.1f);
        glVertex2f(rship+window+155,140);
        glVertex2f(rship+window+160,140);
        glVertex2f(rship+window+160,130);
        glVertex2f(rship+window+155,130);
        window+=10;
    }
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.9f, 0.9f, 0.9f);
    glVertex2f(rship+150,180); glVertex2f(rship+540,180);
    glVertex2f(rship+540,200); glVertex2f(rship+150,200);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 0.5f);
    glVertex2f(rship+150,200); glVertex2f(rship+540,200);
    glVertex2f(rship+540,205); glVertex2f(rship+150,205);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.4f, 0.6f, 0.8f);
    glVertex2f(rship+150,185); glVertex2f(rship+540,185);
    glVertex2f(rship+540,195); glVertex2f(rship+150,195);
    glEnd();

    window=0;
    glBegin(GL_QUADS);
    for(int i=0;i<19;i++){
        glColor3f(0.678f, 0.847f, 0.902f);
        glVertex2f(rship+window+160,185);
        glVertex2f(rship+window+170,185);
        glVertex2f(rship+window+170,195);
        glVertex2f(rship+window+160,195);
        window+=20;
    }
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.9f, 0.9f, 0.9f);
    glVertex2f(rship+150,205); glVertex2f(rship+540,205);
    glVertex2f(rship+530,225); glVertex2f(rship+160,225);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 0.5f);
    glVertex2f(rship+160,225); glVertex2f(rship+530,225);
    glVertex2f(rship+530,230); glVertex2f(rship+160,230);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.4f, 0.6f, 0.8f);
    glVertex2f(rship+160,210); glVertex2f(rship+530,210);
    glVertex2f(rship+530,220); glVertex2f(rship+160,220);
    glEnd();

    window=0;
    glBegin(GL_QUADS);
    for(int i=0;i<18;i++){
        glColor3f(0.678f, 0.847f, 0.902f);
        glVertex2f(rship+window+170,210);
        glVertex2f(rship+window+180,210);
        glVertex2f(rship+window+180,220);
        glVertex2f(rship+window+170,220);
        window+=20;
    }
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.9f, 0.9f, 0.9f);
    glVertex2f(rship+170,230); glVertex2f(rship+310,230);
    glVertex2f(rship+300,245); glVertex2f(rship+180,245);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.678f, 0.847f, 0.902f);
    glVertex2f(rship+180,232); glVertex2f(rship+300,232);
    glVertex2f(rship+293,243); glVertex2f(rship+187,243);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.9f, 0.9f, 0.9f);
    glVertex2f(rship+400,230); glVertex2f(rship+450,230);
    glVertex2f(rship+450,280); glVertex2f(rship+400,280);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.5f, 0.5f);
    glVertex2f(rship+400,280); glVertex2f(rship+450,280);
    glVertex2f(rship+450,285); glVertex2f(rship+400,285);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.9f, 0.9f, 0.9f);
    glVertex2f(rship+210,245); glVertex2f(rship+210,290);
    glVertex2f(rship+250,290); glVertex2f(rship+280,245);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 0.5f);
    glVertex2f(rship+210,245); glVertex2f(rship+210,250);
    glVertex2f(rship+278,250); glVertex2f(rship+280,245);
    glEnd();

    glPopMatrix();
}

void rdisplay() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBegin(GL_QUADS);
    glColor3f(0.678f, 0.847f, 0.902f);
    scaledVertex2f(0, 0); scaledVertex2f(1500, 0);
    scaledVertex2f(1500, 1000); scaledVertex2f(0, 1000);
    glEnd();

    rdrawSky();//ID_43
    rdrawSun();//ID_44
    rdrawStars();//ID_45
    rdrawMountains();//ID_46
    rdrawCastle(900, 550);//ID_47
    rdrawStoneLighthouseLand();//ID_48
    rdrawWaterAndSpeedboat();//ID_49
    rdrawShip();//ID_410
    rdrawCloud(rcloud1X, 900, 40);//ID_411
    rdrawCloud(rcloud2X, 850, 50);//ID_412
    rdrawCloud(rcloud3X, 880, 45);//ID_413
    rRailTrack(-10,15,0);//ID_42
    rWholeTrain(28,15,0);//ID_41


    glutSwapBuffers();
}
void rupdate1(int value) {
    // Move clouds
    rcloud1X += 0.1f;
    rcloud2X += 0.1f;
    rcloud3X += 0.1f;
    if (rcloud1X > 1600) rcloud1X = -100;
    if (rcloud2X > 1600) rcloud2X = -100;
    if (rcloud3X > 1600) rcloud3X = -100;

    // Auto-move ship and speedboat if their flags are set
    if (rshipMoving) {
        rship += 2;
        if (rship > 1400) rship = -100;
    }
    if (rboatMoving) {
        rboatX += 3;
        if (rboatX > 1400) rboatX = -100;
    }
    glutPostRedisplay();
    glutTimerFunc(16, rupdate1, 0);
}
// Keyboard Interaction function


void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-20, 20, -20, 20);
    glMatrixMode(GL_MODELVIEW);
}



//================================================================================
// GLUT Callback Functions
//================================================================================

void mdisplay() {
    glClear(GL_COLOR_BUFFER_BIT | GL_STENCIL_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // ===============================================================================
    // Step 1: Draw the main scene content
    // ===============================================================================
    mDrawSky(0, 0, 0);
    mDrawSkyElements();
    mBuilding(-19.5f, 5.25f, 0.0f, 2.5f, 240, 220, 200, 180, 160, 140);
    mBuilding(19.5f, 5.25f, 0.0f, 2.5f, 240, 220, 200, 180, 160, 140);
    mDrawMountains(0, 0, 0);
    mTree(-18.0f, 4.0f, 0.0f, 0.8f);
    mTree(18.0f, 4.0f, 0.0f, 0.8f);
    mDrawTajMahal(0.0f, 5.1f, 0.0f, 0.85f, 1.0f);
    mDrawGround(0,0,0);
    mDrawForegroundTree(-4.0f, 2.0f, 0.0f, 0.4f);
    mDrawForegroundTree(-5.5f, -3.0f, 0.0f, 0.55f);
    mDrawForegroundTree(-7.0f, -8.0f, 0.0f, 0.7f);
    mDrawForegroundTree(4.0f, 2.0f, 0.0f, 0.4f);
    mDrawForegroundTree(5.5f, -3.0f, 0.0f, 0.55f);
    mDrawForegroundTree(7.0f, -8.0f, 0.0f, 0.7f);
    mDrawFlowerPatch(-3.2f, 2.0f, 3.0f);
    mDrawFlowerPatch(-5.0f, -4.0f, 4.0f);
    mDrawFlowerPatch(-6.8f, -9.5f, 5.0f);
    mDrawFlowerPatch(3.2f, 2.0f, 3.0f);
    mDrawFlowerPatch(5.0f, -4.0f, 4.0f);
    mDrawFlowerPatch(6.8f, -9.5f, 5.0f);

    // Step 2: Use the stencil buffer to create a mask for the reflection.
    glEnable(GL_STENCIL_TEST);
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glStencilFunc(GL_ALWAYS, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    glBegin(GL_QUADS);
        glVertex2f(-2.0f, 2.5f);
        glVertex2f(2.0f, 2.5f);
        glVertex2f(5.0f, -9.0f);
        glVertex2f(-5.0f, -9.0f);
    glEnd();

    // Step 3: Draw the reflected scene only where the stencil mask is 1.
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glStencilFunc(GL_EQUAL, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
    glPushMatrix();
        glTranslatef(0.0f, 5.0f, 0.0f);
        glScalef(1.0, -1.0, 1.0);

        // ===============================================================================
        // Draw the reflected scene (SAME content, drawn again but flipped)
        // ===============================================================================
        mDrawSky(0, 0, 0);
        mDrawSkyElements();
        mBuilding(-19.5f, 5.25f, 0.0f, 2.5f, 240, 220, 200, 180, 160, 140);
        mBuilding(19.5f, 5.25f, 0.0f, 2.5f, 240, 220, 200, 180, 160, 140);
        mDrawMountains(0, 0, 0);
        mTree(-18.0f, 4.0f, 0.0f, 0.8f);
        mTree(18.0f, 4.0f, 0.0f, 0.8f);
        mDrawTajMahal(0.0f, 5.1f, 0.0f, 0.85f, 1.0f);
        mDrawGround(0,0,0);
        mDrawForegroundTree(-4.0f, 2.0f, 0.0f, 0.4f);
        mDrawForegroundTree(-5.5f, -3.0f, 0.0f, 0.55f);
        mDrawForegroundTree(-7.0f, -8.0f, 0.0f, 0.7f);
        mDrawForegroundTree(4.0f, 2.0f, 0.0f, 0.4f);
        mDrawForegroundTree(5.5f, -3.0f, 0.0f, 0.55f);
        mDrawForegroundTree(7.0f, -8.0f, 0.0f, 0.7f);
        mDrawFlowerPatch(-3.2f, 2.0f, 3.0f);
        mDrawFlowerPatch(-5.0f, -4.0f, 4.0f);
        mDrawFlowerPatch(-6.8f, -9.5f, 5.0f);
        mDrawFlowerPatch(3.2f, 2.0f, 3.0f);
        mDrawFlowerPatch(5.0f, -4.0f, 4.0f);
        mDrawFlowerPatch(6.8f, -9.5f, 5.0f);

    glPopMatrix();
    glDisable(GL_STENCIL_TEST);

    // Step 4: Draw all foreground elements that are not reflected.
    mDrawPondAndBorders(0, 0, 0);
    mRailTrack(0.0f, 0.0f, 0.0f);
    mWholeTrain(mTrainX, -3.34f, 0.0f, 0.8f);
    mDrawSmoke();

        //glutTimerFunc(24000,display4,0);

    glutSwapBuffers();
}

void mupdate(int value) {
    if (mIsTrainMoving) {
        mTrainX -= 0.08f;
        if (mTrainX < -120.0f) {
            mTrainX = 40.0f;
        }
    }
    if (mIsFountainOn) {
        mWaterAnim += 0.1f;
    }
    if (mAreTreesSwaying) {
        mLeafSway += 0.05f;
    }
    if (mAreFlowersSwaying) {
        mFlowerSway += 0.06f;
    }

    mCloud1X += 0.02f;
    if (mCloud1X > 24.0f) {
        mCloud1X = -24.0f;
    }
    mCloud2X += 0.015f;
    if (mCloud2X > 24.0f) {
        mCloud2X = -24.0f;
    }

    if (mIsBird1Moving) {
        mBird1X += 0.03f;
        if (mBird1X > 24.0f) {
            mBird1X = -24.0f;
        }
    }
    if (mIsBird2Moving) {
        mBird2X += 0.025f;
        if (mBird2X > 24.0f) {
            mBird2X = -24.0f;
        }
    }

    if (mSceneMode == 0 && mSunY > 3.5f) {
        mSunY -= 0.005f;
    }

    // Splash animation
    if (mIsFountainOn && mSplashCount < MAX_SPLASHES && (rand() % 4) == 0) {
        mSplashX[mSplashCount] = ((rand() % 300) / 100.0f) - 1.5f;
        mSplashY[mSplashCount] = -4.5f + ((rand() % 100) / 100.0f);
        mSplashRadius[mSplashCount] = 0.02f;
        mSplashAlpha[mSplashCount] = 1.0f;
        mSplashActive[mSplashCount] = 1;
        mSplashCount++;
    }
    for (int i = 0; i < mSplashCount; ) {
        if (mSplashActive[i]) {
            mSplashRadius[i] += 0.015f;
            mSplashAlpha[i] -= 0.02f;
            if (mSplashAlpha[i] <= 0.0f) {
                mSplashActive[i] = 0;
            }
            i++;
        } else {
            mSplashX[i] = mSplashX[mSplashCount - 1];
            mSplashY[i] = mSplashY[mSplashCount - 1];
            mSplashRadius[i] = mSplashRadius[mSplashCount - 1];
            mSplashAlpha[i] = mSplashAlpha[mSplashCount - 1];
            mSplashActive[i] = mSplashActive[mSplashCount - 1];
            mSplashCount--;
        }
    }

    // Smoke Puff Generation & Update
    if (mIsTrainMoving && mActiveSmokePuffs < MAX_SMOKE_PUFFS && rand() % 15 == 0) {
        mSmokeActive[mActiveSmokePuffs] = 1;
        mSmokeX[mActiveSmokePuffs] = mTrainX + (-15.0f * 0.8f);
        mSmokeY[mActiveSmokePuffs] = -3.34f + (-12.0f * 0.8f);
        mSmokeRadius[mActiveSmokePuffs] = 0.2f;
        mSmokeAlpha[mActiveSmokePuffs] = 0.8f;
        mActiveSmokePuffs++;
    }
    int alive_puffs = 0;
    for (int i = 0; i < mActiveSmokePuffs; i++) {
        mSmokeY[i] += 0.04f;
        mSmokeX[i] -= 0.01f;
        mSmokeRadius[i] += 0.015f;
        mSmokeAlpha[i] -= 0.01f;
        if (mSmokeAlpha[i] > 0.0f) {
            if (i != alive_puffs) {
                mSmokeX[alive_puffs] = mSmokeX[i];
                mSmokeY[alive_puffs] = mSmokeY[i];
                mSmokeRadius[alive_puffs] = mSmokeRadius[i];
                mSmokeAlpha[alive_puffs] = mSmokeAlpha[i];
                mSmokeActive[alive_puffs] = mSmokeActive[i];
            }
            alive_puffs++;
        }
    }
    mActiveSmokePuffs = alive_puffs;

    glutPostRedisplay();
    glutTimerFunc(16, mupdate, 0);
}


void mreshape(int w, int h) {
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    mWindowWidth = w;
    mWindowHeight = h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-20, 20, -20, 20);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void minit() {
    srand((unsigned int)time(0));
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

//ANIM1
void update(int value) {
_move -= .07;
 if (_move < -120.0f) { // Adjust this value based on your scene's width
        _move = 20.0f;
    }

glutPostRedisplay();
glutTimerFunc(20, update, 0);
}

//ANIM2
void update1(int value) {
    if (windmillMoving) {
        _angle1 += 0.8f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update1, 0);
}

//ANIM3
void update2(int value) {
    _angle += 1.0f;
    if (_angle > 360.0f) {
        _angle -= 360.0f;
    }


    glutPostRedisplay();
    glutTimerFunc(16, update2, 0);
}


//ANIM4
void supdatetree(int value) {
    if (treeMoving) {
        angle += 0.1f;
        if (angle > 2 * 3.1416f)
            angle -= 2 * 3.1416f;
    }
    glutPostRedisplay();
    glutTimerFunc(30, supdatetree, 0);
}


/* 2nd scene display */
void display() {

    glClearColor(0.75f, 0.75f, 0.75f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT); // Clear the color buffer with current clearing color

    if (sisNight)
        sBgNight();
    else{
    sBackgroundDay(0,0,0);
    cloud();
    if (!isRaining)
            drawSun(15.0f, 15.0f, 1.6f);
    sTree(7.0f, -7.0f); // beside house right
    sTree(-6.0f, -7.0f);    // beside house left
    sTree(-19.0f, -7.0f); //leftmost 1
    sTree(-16.0f, -7.0f);  //leftmost 2
    sTree(-17.5f, -10.0f);  //leftmost lower middle
    sTree(-19.0f, -13.0f);
    sTree(-16.0f, -13.0f);
    sTree(-17.5f, -16.0f);  //leftmost lower middle
    sTree(17.5f, -7.0f);
    sTree(18.5f, -10.0f);
    sTree(16.5f, -13.0f);
    sTree(18.5f, -16.0f);
    sRailTrack(-10,0,0);
    sWholeTrain(29,0,0);
    sModernWindmill(6,3.9,3);
    sModernWindmill(-6,3.9,3);
    sModernWindmill(-9,3.9,3);
    sModernWindmill(9,3.9,3);
    sModernWindmill(-3,3.9,3);
    sModernWindmill(0,3.9,3);
    sModernWindmill(3,3.9,3);
    //sHouse(10.5,5,0,0.5,0.5,1); //small in horizon
    sHouse(-13.5,7,0,1,1.4,1); //bigger beside windmill
    sWindmill(-11.4,5,0); //left
    sWindmill(13,5,0); //right
    drawTreeSilhouette(-17.3f, 0.0f);
    drawTreeSilhouette(-18.3f, 0.0f);
    drawTreeSilhouette(-19.3f, 0.0f);
    drawTreeSilhouette(-16.3f, 0.0f);
    drawTreeSilhouette(-15.3f, 0.0f);
    drawTreeSilhouette(-14.0f, 0.0f);
    drawTreeSilhouette(15.5f, 0.0f);
    drawTreeSilhouette(17.1f, 0.0f);
    drawTreeSilhouette(18.9f, 0.0f);
    drawRaindrops();
drawPuddles();
    }

    //glutTimerFunc(22000,display3,0);



    glFlush();
}
// Animation update function
// ID29: Aupdate
void Aupdate(int value) {
    trainMove -= 0.2f; // Move train to the left
    // Reset train position when it goes off screen to create a continuous loop
    if (trainMove < -100.0f) { // Adjust this value based on your scene's width
        trainMove = 20.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, Aupdate, 0);
}

//calling seconf scene
// Display function
// ID30: Adisplay

//first scene
void Adisplay() {
    glClearColor(0.5f, 0.7f, 1.0f, 1.0f); // Sky blue background
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw scene elements in order (background to foreground)
    AdrawMorningSky();
    AdrawHills();
    // Animated clouds
    AdrawAnimatedCloud(cloud1Position, 17.0f);
    AdrawAnimatedCloud(cloud2Position, 15.0f);

    // Draw trees with storm shaking effect
    AdrawTree(tree1X + shakeOffsetX, -8+ shakeOffsetY, 1.0f);
    AdrawTree(tree2X + shakeOffsetX, -8 + shakeOffsetY, 1.0f);
    AdrawTree(tree3X + shakeOffsetX, -8 + shakeOffsetY, 1.0f);
    AdrawTree(tree4X + shakeOffsetX, -1 + shakeOffsetY, 1.0f);
    AdrawTree(tree5X + shakeOffsetX, -3+ shakeOffsetY, 1.0f);
    AdrawTree(tree6X + shakeOffsetX, -1.9+ shakeOffsetY, 1.0f);
    // Draw lamp posts
    AdrawLampPost(-6, 20);
    AdrawLampPost(4, 20);

    AdrawGround();
    AstationMainBuilding(); // Wider building
    AdrawPlatform(); // Contains benches, phone boxes, signals, and extra lamp posts now
    AstationEntrance(); // Adjusted for wider building
    AplatformCanopy(); // Adjusted for wider building
    AdecorativeElements(); // Draws windows, adjusted for wider building

    AstationSign();
    AclockTower(); // Larger, central clock

    // Draw the rail track and train (now with global movement applied)
    // Adjusted Y-coordinates to align with the platform
    AdrawRailTrack(-10.0f, 2.5f, 0.0f); // Tracks Y adjusted to be near platform base
    AdrawRailTrack(-10.0f, 0.7f, 0.0f); // Tracks Y adjusted to be near platform base
    AdrawWholeTrain(28.0f, 2.5f, 0.0f); // Train Y adjusted to align with platform
    //drawPlatform(); // Contains benches, phone boxes, signals, and extra lamp posts now
    //glutTimerFunc(20000,display2,0);
    glFlush();
}
// ID31: Acloud1Update
void Acloud1Update(int value) {
    if (cloud1Position > 22.0f)
        cloud1Position = -22.0f;
    cloud1Position += cloud1Speed;
    glutPostRedisplay();
    glutTimerFunc(16, Acloud1Update, 0);
}
// ID32: Acloud2Update
void Acloud2Update(int value) {
    if (cloud2Position > 22.0f)
        cloud2Position = -22.0f;
    cloud2Position += cloud2Speed;
    glutPostRedisplay();
    glutTimerFunc(16, Acloud2Update, 0);

}
// ID33: AshakeUpdate
void AshakeUpdate(int value) {
    if (isShaking) {
        shakeTimer += 0.016f; // 16ms per frame

        // Calculate shake intensity (starts strong, fades out)
        float progress = shakeTimer / shakeDuration;
        shakeIntensity = 0.5f * (1.0f - progress); // Increased intensity for storm effect

        // Generate random shake offsets for storm-like movement
        shakeOffsetX = (float)(rand() % 200 - 100) / 100.0f * shakeIntensity;
        shakeOffsetY = (float)(rand() % 200 - 100) / 100.0f * shakeIntensity;

        // Add some wind-like horizontal movement
        shakeOffsetX += sin(shakeTimer * 10.0f) * shakeIntensity * 0.3f;

        // Stop shaking when duration is over
        if (shakeTimer >= shakeDuration) {
            isShaking = false;
            shakeIntensity = 0.0f;
            shakeOffsetX = 0.0f;
            shakeOffsetY = 0.0f;
            shakeTimer = 0.0f;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, AshakeUpdate, 0);
}
// ID34: Amouse
void Amouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        // Left click to start sunrise
        if (!isRising ) {
            isRising = true;
            sunY = -15.0f;
            sunPosition = -15.0f;
        }

    }
    if (state == GLUT_DOWN) { // Only handle mouse button press
        if (button == GLUT_RIGHT_BUTTON) {
            rtrainMoving = false; // Stop the train
        }
        else if (button == GLUT_LEFT_BUTTON) {
            rtrainMoving = true; // Start the train
            rtrainSpeed = 0.12f; // Faster speed
        }
    }
    else if (state == GLUT_UP && button == GLUT_LEFT_BUTTON) {
        rtrainSpeed = 0.06f; // Reset to normal speed on left button release
    }
    if (state != GLUT_DOWN) {
        return;
    }
    float worldX = ((float)x / mWindowWidth) * 40.0f - 20.0f;
    float worldY = ((float)(mWindowHeight - y) / mWindowHeight) * 40.0f - 20.0f;

    if (button == GLUT_LEFT_BUTTON) { // Train and Birds
        const float tr_s=0.8f;
        const float tr_y=-3.34f;
        const float tr_lx_min=-17.f;
        const float tr_lx_max=63.3f;
        const float tr_ly_min=-17.7f;
        const float tr_ly_max=-13.14f;
        float tr_wx_min=(tr_lx_min*tr_s)+mTrainX;
        float tr_wx_max=(tr_lx_max*tr_s)+mTrainX;
        float tr_wy_min=(tr_ly_min*tr_s)+tr_y;
        float tr_wy_max=(tr_ly_max*tr_s)+tr_y;
        if (worldX>=tr_wx_min && worldX<=tr_wx_max && worldY>=tr_wy_min && worldY<=tr_wy_max) {
            mIsTrainMoving = !mIsTrainMoving;
            return;
        }

        const float b_lx_min=-0.02f;
        const float b_lx_max=0.201f;
        const float b_ly_min=-0.03f;
        const float b_ly_max=0.04f;
        float b1_wx_min=(b_lx_min*12.f)+mBird1X;
        float b1_wx_max=(b_lx_max*12.f)+mBird1X;
        float b1_wy_min=(b_ly_min*12.f)+12.f;
        float b1_wy_max=(b_ly_max*12.f)+12.f;
        if (worldX>=b1_wx_min && worldX<=b1_wx_max && worldY>=b1_wy_min && worldY<=b1_wy_max) {
            mIsBird1Moving = !mIsBird1Moving;
            return;
        }

        float b2_wx_min=(b_lx_min*10.f)+mBird2X;
        float b2_wx_max=(b_lx_max*10.f)+mBird2X;
        float b2_wy_min=(b_ly_min*10.f)+14.f;
        float b2_wy_max=(b_ly_max*10.f)+14.f;
        if (worldX>=b2_wx_min && worldX<=b2_wx_max && worldY>=b2_wy_min && worldY<=b2_wy_max) {
            mIsBird2Moving = !mIsBird2Moving;
            return;
        }
    }
    else if (button == GLUT_RIGHT_BUTTON) { // Scenery
        if (worldX>=-1.7f && worldX<=1.7f && worldY>=(-2.5f-3.25f) && worldY<=(1.0f-3.25f)) {
            mIsFountainOn = !mIsFountainOn;
            return;
        }
        const float fgTrees[][3] = {{-4,2,0.4},{-5.5,-3,0.55},{-7,-8,0.7},{4,2,0.4},{5.5,-3,0.55},{7,-8,0.7}};
        for(int i=0; i<6; ++i) {
            if (worldX>=(-4.1f*fgTrees[i][2])+fgTrees[i][0] && worldX<=(4.1f*fgTrees[i][2])+fgTrees[i][0] && worldY>=(0*fgTrees[i][2])+fgTrees[i][1] && worldY<=(14*fgTrees[i][2])+fgTrees[i][1]) {
                mAreTreesSwaying=!mAreTreesSwaying;
                return;
            }
        }
        const float bgTrees[][3] = {{-18,4,0.8},{18,4,0.8}};
        for(int i=0; i<2; ++i) {
            if (worldX>=(-2.5f*bgTrees[i][2])+bgTrees[i][0] && worldX<=(1*bgTrees[i][2])+bgTrees[i][0] && worldY>=(-3*bgTrees[i][2])+bgTrees[i][1] && worldY<=(9.6*bgTrees[i][2])+bgTrees[i][1]) {
                mAreTreesSwaying=!mAreTreesSwaying;
                return;
            }
        }
        const float flowerPatches[][3] = {{-3.2,2,3},{-5,-4,4},{-6.8,-9.5,5},{3.2,2,3},{5,-4,4},{6.8,-9.5,5}};
        for(int i=0; i<6; ++i) {
            if (worldX>=(-0.15f*flowerPatches[i][2])+flowerPatches[i][0] && worldX<=(0.15f*flowerPatches[i][2])+flowerPatches[i][0] && worldY>=(0*flowerPatches[i][2])+flowerPatches[i][1] && worldY<=(0.38f*flowerPatches[i][2])+flowerPatches[i][1]) {
                mAreFlowersSwaying=!mAreFlowersSwaying;
                return;
            }
        }
    }
    // Windmill 1 (left) click toggle
float dx1 = worldX - windmill1X;
float dy1 = worldY - windmill1Y;
if (dx1 * dx1 + dy1 * dy1 <= windmillRadius * windmillRadius) {
    windmillMoving = !windmillMoving; // or windmill1Moving if you want separate control
    return;
}

// Windmill 2 (right) click toggle
float dx2 = worldX - windmill2X;
float dy2 = worldY - windmill2Y;
if (dx2 * dx2 + dy2 * dy2 <= windmillRadius * windmillRadius) {
    windmillMoving = !windmillMoving; // or windmill2Moving if you want separate control
    return;
}


}
// ID35: Akeyboard
void Akeyboard(unsigned char key, int x, int y) {
        if (key == '1') scene = 0;
    if (key == '2') scene = 1;
    if (key == '3') scene = 2;
    if (key == '4') scene = 3;
    switch (key) {
        case 'c': // Move clouds left
            cloud1Position -= 0.5f;
            cloud2Position -= 0.5f;
            break;
        case 'v': // Move clouds right
            cloud1Position += 0.5f;
            cloud2Position += 0.5f;
            break;
        case 'r':
        case 'R':
            // Reset sun position
            isRising = false;

            sunY = -15.0f;
            sunPosition = -15.0f;
            skyColorR = 0.2f;
            skyColorG = 0.3f;
            skyColorB = 0.6f;
            break;

        case 'l':
        case 'L':
            // Slow down animation
            if (sunRiseSpeed > 0.005f) {
                sunRiseSpeed -= 0.005f;
            }
            break;

        case 'x':
        case 'X':
            // Move trees down
            tree1X -= treeMoveSpeed;
            tree2X -= treeMoveSpeed;
            tree3X -= treeMoveSpeed;
            tree4X -= treeMoveSpeed;
            tree5X -= treeMoveSpeed;
            tree6X -= treeMoveSpeed;
            break;
        case 't':
        case 'T':
            // Reset tree positions
            tree1X = -15.0f;
            tree2X = -10.0f;
            tree3X = -5.0f;
            tree4X = 5.0f;
            tree5X = 10.0f;
            tree6X = 15.0f;
            break;
             case 'e':
        case 'E':
            // Trigger earthquake/storm effect
            if (!isShaking) {
                isShaking = true;
                shakeTimer = 0.0f;
                shakeIntensity = 0.5f;
            }
            break;
        case 27: // ESC key
            exit(0);
            break;
    }
        switch (key) {
        // Scene Mode Controls
    case 'm':
    case 'M':
        mSceneMode = 1; // Day Mode
        mSunY = 14.0f;  // Reset sun position
        break;
    case 'h':
    case 'H':
        mSceneMode = 0; // Dusk/Sunset Mode
        break;
    case 'n':
    case 'N':
        mSceneMode = 2; // Night Mode
        break;

        // Animation Toggle Controls
    case 'o':
    case 'O':
        mAreTreesSwaying = !mAreTreesSwaying;
        break;
    case 'f':
    case 'F':
        mAreFlowersSwaying = !mAreFlowersSwaying;
        break;
    case 'p':
    case 'P':
        mIsFountainOn = !mIsFountainOn;
        break;
    case 'b':
    case 'B':
        mIsBird1Moving = !mIsBird1Moving;
        mIsBird2Moving = !mIsBird2Moving;
        break;
    }
       switch (key) {
        case 'j':
        case 'J':
            isNight = true;
            glutPostRedisplay();
            break;
        case 'k':
        case 'K':
            isNight = false;
            glutPostRedisplay();
            break;
        case 'y':
        case 'Y':
            rboatMoving = !rboatMoving;
            glutPostRedisplay();
            break;
        case 'z':
        case 'Z':
            rshipMoving = !rshipMoving;
            glutPostRedisplay();
            break;
            case 'g':
        case 'G':
            sisNight = 1;
            break;
        case 'i':
        case 'I':
            sisNight = 0;
            break;

        case 'q':
        case 'Q':
            windmillMoving = false;
            break;
        case 'u':
        case 'U':
            windmillMoving = true;
            break;
            case 'a':
        case 'A':
            treeMoving = false;
            break;
        case 'w':
        case 'W':
            treeMoving = true;
            break;
        case 'd':
        case 'D':
            isRaining = true;
            hasRained = true; // So puddles can appear after rain
            break;
        case 's':
        case 'S':
            isRaining = false;
            break;
                case 'n':
    case 'N':
        mSceneMode = 2; // Night Mode
        break;

               }

    glutPostRedisplay();
}
// Main function

//calling first scene
void alldisplay() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    if (scene == 0) {
        Adisplay();
    } else if (scene == 1) {
        display();
    } else if (scene == 2) {
        // Draw scene 2
        mdisplay();
    } else if (scene == 3) {
        // Draw scene 3
        rdisplay();
    }

    glFlush();
}
void sceneTimer(int value) {
    scene = value; // Jump to the scene you want
    glutPostRedisplay();
     if (scene == 1) {
        _move = 10.0f; // or whatever your starting value is
    }
     if (scene == 2) {
        mTrainX = 40.0f; // or whatever your starting value is
    }

    // If you want to auto-advance, set another timer:
    if (scene < 3) // If not last scene
        glutTimerFunc(10000, sceneTimer, scene + 1); // Go to next scene after 10s
}
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(1500, 1000); // Larger window for better view
    glutCreateWindow("Train journey");
    glutDisplayFunc(alldisplay);
    gluOrtho2D(-20, 20, -20, 20);
    init();
     glutTimerFunc(10000, sceneTimer, 1);
    glutTimerFunc(300, rupdate, 0);
    glutTimerFunc(39000, rupdate1, 0);  //train
    glutTimerFunc(300, Aupdate, 0); // Start the animation timer
    glutTimerFunc(0, Acloud1Update, 0);
    glutTimerFunc(0, Acloud2Update, 0);
    glutTimerFunc(0, AsunriseUpdate, 0);
    glutTimerFunc(0, AshakeUpdate, 0);
    glutTimerFunc(0, update, 0); // train
    glutTimerFunc(200, update1, 0); //windmill
    glutTimerFunc(200, update2, 0); // modern windmill
        glutTimerFunc(200, supdatetree, 0); // tree
        glutTimerFunc(20, updateRainTimer, 0);
    glutKeyboardFunc(Akeyboard);
    glutMouseFunc(Amouse);
    minit();
    glutReshapeFunc(mreshape);
    glutTimerFunc(4000, mupdate, 0); // train

    glutMainLoop();
    return 0;
}
