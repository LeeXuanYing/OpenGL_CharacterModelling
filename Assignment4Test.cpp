#include <Windows.h>
#include <gl/glut.h>
#include <math.h>
#include <vector>
#include <fstream>


#define M_PI 3.142

// Left Arm Wave
int leftArmWaveCount = 0;
bool leftArmWavingUp = true;
bool leftArmReturningToNeutral = false;

// Right Arm Wave
int rightArmWaveCount = 0;
bool rightArmWavingUp = true;
bool rightArmReturningToNeutral = false;

// Left Leg Kick
int leftLegKickCount = 0;
bool leftLegKickingForward = true;
bool leftLegReturningToNeutral = false;

// Right Leg Kick
int rightLegKickCount = 0;
bool rightLegKickingForward = true;
bool rightLegReturningToNeutral = false;

float angle = 0.0f;
float angleX = 0.0f;
float angleY = 0.0f;
float lx = 0.0f, lz = -1.0f, ly = 0.0f;
float x = 0.0f, z = 5.0f, y = 1.0f;
static int RightHandRotation = 0;
static int LeftHandRotation = 0.0f;
static int LeftLegRotation = 0.0f;
static int RightLegRotation = 0.0f;


GLUquadric* IDquadric;

float deltaAngle = 0.0f;
float deltaMove = 0;
float deltaMoveY = 0;
float deltaStrafe = 0.0f;
int xOrigin = 0;
int yOrigin = 0;

static int menuId;
static int window;
static int value = 1;

void waveLeftArm(int value) {
	// After 3 waves, begin returning to neutral
	if (leftArmWaveCount >= 3) {
		leftArmReturningToNeutral = true;
	}

	// Returning to neutral position
	if (leftArmReturningToNeutral) {
		if (LeftHandRotation < 0) {
			LeftHandRotation += 10;
			if (LeftHandRotation > 0) LeftHandRotation = 0; // Clamp to 0
		}
		else if (LeftHandRotation > 0) {
			LeftHandRotation -= 10;
			if (LeftHandRotation < 0) LeftHandRotation = 0; // Clamp to 0
		}
		else {
			// Done resetting
			leftArmWaveCount = 0;
			leftArmReturningToNeutral = false;
			leftArmWavingUp = true;
			glutPostRedisplay();
			return;
		}
	}
	else {
		// Perform waving
		if (leftArmWavingUp) {
			LeftHandRotation -= 10;
			if (LeftHandRotation <= -135)
				leftArmWavingUp = false;
		}
		else {
			LeftHandRotation += 10;
			if (LeftHandRotation >= -75) {
				leftArmWavingUp = true;
				leftArmWaveCount++;
			}
		}
	}

	glutPostRedisplay();
	glutTimerFunc(50, waveLeftArm, 0);
}

void waveRightArm(int value) {
	if (rightArmWaveCount >= 3) {
		rightArmReturningToNeutral = true;
	}

	if (rightArmReturningToNeutral) {
		if (RightHandRotation > 0) {
			RightHandRotation -= 10;
			if (RightHandRotation < 0) RightHandRotation = 0;
		}
		else if (RightHandRotation < 0) {
			RightHandRotation += 10;
			if (RightHandRotation > 0) RightHandRotation = 0;
		}
		else {
			// Reset all flags
			rightArmWaveCount = 0;
			rightArmReturningToNeutral = false;
			rightArmWavingUp = true;
			glutPostRedisplay();
			return;
		}
	}
	else {
		if (rightArmWavingUp) {
			RightHandRotation += 10;
			if (RightHandRotation >= 135)
				rightArmWavingUp = false;
		}
		else {
			RightHandRotation -= 10;
			if (RightHandRotation <= 75) {
				rightArmWavingUp = true;
				rightArmWaveCount++;
			}
		}
	}

	glutPostRedisplay();
	glutTimerFunc(50, waveRightArm, 0);
}

void kickLeftLeg(int value) {
	if (leftLegKickCount >= 3) {
		leftLegReturningToNeutral = true;
	}

	if (leftLegReturningToNeutral) {
		if (LeftLegRotation > 0) {
			LeftLegRotation -= 7;
			if (LeftLegRotation < 0) LeftLegRotation = 0;
		}
		else if (LeftLegRotation < 0) {
			LeftLegRotation += 7;
			if (LeftLegRotation > 0) LeftLegRotation = 0;
		}
		else {
			leftLegKickCount = 0;
			leftLegReturningToNeutral = false;
			leftLegKickingForward = true;
			glutPostRedisplay();
			return;
		}
	}
	else {
		if (leftLegKickingForward) {
			LeftLegRotation += 10;
			if (LeftLegRotation >= 60)
				leftLegKickingForward = false;
		}
		else {
			LeftLegRotation -= 10;
			if (LeftLegRotation <= -45) {
				leftLegKickingForward = true;
				leftLegKickCount++;
			}
		}
	}

	glutPostRedisplay();
	glutTimerFunc(50, kickLeftLeg, 0);
}

void kickRightLeg(int value) {
	if (rightLegKickCount >= 3) {
		rightLegReturningToNeutral = true;
	}

	if (rightLegReturningToNeutral) {
		if (RightLegRotation > 0) {
			RightLegRotation -= 10;
			if (RightLegRotation < 0) RightLegRotation = 0;
		}
		else if (RightLegRotation < 0) {
			RightLegRotation += 10;
			if (RightLegRotation > 0) RightLegRotation = 0;
		}
		else {
			rightLegKickCount = 0;
			rightLegReturningToNeutral = false;
			rightLegKickingForward = true;
			glutPostRedisplay();
			return;
		}
	}
	else {
		if (rightLegKickingForward) {
			RightLegRotation += 10;
			if (RightLegRotation >= 60)
				rightLegKickingForward = false;
		}
		else {
			RightLegRotation -= 10;
			if (RightLegRotation <= -45) {
				rightLegKickingForward = true;
				rightLegKickCount++;
			}
		}
	}

	glutPostRedisplay();
	glutTimerFunc(50, kickRightLeg, 0);
}

void menu(int num) {
	if (num == 0) {
		glutDestroyWindow(window);
		exit(0);
	}
	else {
		value = num;
	}
	if (value == 2) {
		PlaySound(TEXT("C:\\zmisc\\Future_Bossa.wav"), NULL, SND_ASYNC);
	}
	if (value == 3) {
		PlaySound(NULL, 0, 0);
	}
	if (value == 4) {
		lx = 0.0f, lz = -1.0f, ly = 0.0f;
		x = 0.0f, z = 5.0f, y = 1.0f;
	}
	if (value == 5) {
		glutTimerFunc(0, waveLeftArm, 0);
		leftArmWaveCount = 0; //Reset the counter so it can be used again
	}
	if (value == 6) {
		glutTimerFunc(0, waveRightArm, 0);
		rightArmWaveCount = 0;
	}
	if (value == 7) {
		glutTimerFunc(0, kickLeftLeg, 0);
		leftLegKickCount = 0;
	}
	if (value == 8) {
		glutTimerFunc(0, kickRightLeg, 0);
		rightLegKickCount = 0;
	}
	glutPostRedisplay();

}

void createMenu(void) {
	menuId = glutCreateMenu(menu);
	glutAddMenuEntry("Play Music", 2);
	glutAddMenuEntry("Disable Music", 3);
	glutAddMenuEntry("Reset Camera", 4);
	glutAddMenuEntry("Left Arm Wave", 5);
	glutAddMenuEntry("Right Arm Wave", 6);
	glutAddMenuEntry("Left Leg Kick", 7);
	glutAddMenuEntry("Right Leg Kick", 8);
	glutAddMenuEntry("Quit", 0);
	glutAttachMenu(GLUT_RIGHT_BUTTON);
}


static float fronthair[16] = // Shear matrix for front hair bang.
{
   1.0, 0.0, 2.0, 0.0,
   0.0, 1.0, 0.0, 0.0,
   0.0, -2.5, 1.0, 0.0,
   0.0, 0.0, 0.0, 1.0
};

static float sidehair[16] = // Shear matrix for side hair (left).
{
   1.0, 0.3, 0.0, 0.0,
   -0.2, 1.0, 0.0, 0.0,
   0.0, 0.0, 1.0, 0.0,
   0.0, 0.0, 0.0, 1.0
};


static float sidehair2[16] = // Shear matrix for side hair (right).
{
   1.0, 0.0, 1.3, 0.0,
   0.0, 1.0, 0.0, 0.0,
   0.0, 0.0, 1.0, 0.0,
   0.0, 0.0, 0.0, 1.0
};

static float ribbonCore[16] = // Shear matrix for hair ribbon.
{
   1.0, 0.0, 0.0, 0.0,
   0.5, 1.0, 0.0, 0.0,
   0.0, 0.0, 1.0, 0.0,
   0.0, 0.0, 0.0, 1.0
};

static float ribbonLeft[16] = // Shear matrix for hair ribbon (left).
{
   1.0, 3.5, 0.0, 0.0,
   0.0, 1.0, 0.0, 0.0,
   0.0, 0.0, 1.0, 0.0,
   0.0, 0.0, 0.0, 1.0
};

static float ribbonRight[16] = // Shear matrix for hair ribbon (right).
{
   1.0, 0.5, 0.0, 0.0,
   0.0, 1.0, 0.0, 0.0,
   0.0, 0.0, 1.0, 0.0,
   0.0, 0.0, 0.0, 1.0
};

static float clothRibbon[16] = // Shear matrix for cloth ribbon (left).
{
   1.0, 0.9, 0.9, 0.0,
   0.0, 1.0, 0.0, 0.0,
   0.0, 0.0, 1.0, 0.0,
   0.0, 0.0, 0.0, 1.0
};

static float clothRibbon2[16] = // Shear matrix for cloth ribbon (right).
{
   1.0, -0.9, -0.9, 0.0,
   0.0, 1.0, 0.0, 0.0,
   0.0, 0.0, 1.0, 0.0,
   0.0, 0.0, 0.0, 1.0
};

void changeSize(int w, int h)
{
	if (h == 0)
		h = 1;

	float ratio = w * 1.0 / h;

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glViewport(0, 0, w, h);
	gluPerspective(45.0f, ratio, 0.1f, 100.0f);
	glMatrixMode(GL_MODELVIEW);
}

void drawHemisphere(float radius, int slices, int stacks) {
	// Draw the upper half of a sphere (hemisphere)
	glPushMatrix();
	for (int i = 0; i < stacks / 2; ++i) {
		float theta1 = i * M_PI / stacks;
		float theta2 = (i + 1) * M_PI / stacks;

		glBegin(GL_QUAD_STRIP);
		for (int j = 0; j <= slices; ++j) {
			float phi = (j * 2) * M_PI / slices;
			float x1 = radius * sin(theta1) * cos(phi);
			float y1 = radius * cos(theta1);
			float z1 = radius * sin(theta1) * sin(phi);
			float x2 = radius * sin(theta2) * cos(phi);
			float y2 = radius * cos(theta2);
			float z2 = radius * sin(theta2) * sin(phi);
			glVertex3f(x1, y1, z1);
			glVertex3f(x2, y2, z2);
		}
		glEnd();
	}
	glPopMatrix();
}

void drawRightTriangle()
{
	glBegin(GL_POLYGON);
	// Front face
	glVertex3f(-0.1f, -0.22f, 0.7f); // Top right
	glVertex3f(-0.35f, -0.22f, 0.7f); // Left
	glVertex3f(-0.1f, -0.33f, 0.7f); // Bottom right

	//Top Face
	glVertex3f(-0.1f, -0.33f, 0.6f); // Top right
	glVertex3f(-0.1f, -0.22f, 0.6f); // Left
	glVertex3f(-0.35f, -0.22f, 0.6f); // Bottom right
	glVertex3f(-0.35f, -0.22f, 0.7f); // Left

	glEnd();

	//Back Face
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.1f, -0.22f, 0.6f); // Top right
	glVertex3f(-0.35f, -0.22f, 0.6f); // Left
	glVertex3f(-0.1f, -0.33f, 0.6f); // Bottom right	
	glEnd();

	glBegin(GL_QUADS);
	//Bottom Face
	glVertex3f(-0.1f, -0.33f, 0.7f); // Bottom Right
	glVertex3f(-0.1f, -0.33f, 0.6f); // Bottom Right (Behind)
	glVertex3f(-0.35f, -0.22f, 0.6f); // Top Left (Behind)
	glVertex3f(-0.35f, -0.22f, 0.7f); // Top Left

	glEnd();

}


void drawEye() {

	//eyebrow
	glPushMatrix();
	glColor3f(0.0f, 0.0f, 0.0f);
	glTranslatef(0.225f, 1.125f, 0.7f);
	glScalef(0.4, 0.075, 0.05);
	glutSolidCube(1.0);
	glPopMatrix();

	//upper part of eye
	glPushMatrix();
	glColor3f(0.35f, 0.35f, 0.35f);
	glTranslatef(0.2f, 0.96f, 0.7f);
	glScalef(0.275, 0.25, 0.05);
	glutSolidCube(1.0);
	glPopMatrix();

	//lower part of eye
	glPushMatrix();
	glColor3f(0.8f, 0.8f, 0.8f);
	glTranslatef(0.2f, 0.875f, 0.7f);
	glScalef(0.275, 0.125, 0.05);
	glutSolidCube(1.0);
	glPopMatrix();

	//pupil
	glPushMatrix();
	glColor3f(0.73f, 0.0f, 0.41f);
	glTranslatef(0.175f, 0.96f, 0.725f);
	glScalef(0.075, 0.15, 0.05);
	glutSolidCube(1.0);
	glPopMatrix();

	//white highlight on pupil
	glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f);
	glTranslatef(0.3f, 0.935f, 0.725f);
	glScalef(0.07, 0.045, 0.05);
	glutSolidCube(1.0);
	glPopMatrix();


}

void drawSmile() {
	float radius = 0.3;
	int num_segments = 100;
	float angle_start = M_PI / 6; // Start angle
	float angle_end = 5 * M_PI / 6; // End angle

	glBegin(GL_LINE_STRIP);
	for (int i = 0; i <= num_segments; ++i) {
		float angle = angle_start + (angle_end - angle_start) * i / num_segments;
		float x = radius * cos(angle);
		float y = radius * sin(angle);
		glVertex3f(x, y, 0);
	}
	glEnd();
}

void drawRibbon() {

	//Ribbon Core
	glPushMatrix();
	glColor3f(0.9f, 0.9f, 0.9f);
	glTranslatef(-0.6f, 1.75f, 0.0f);
	glScalef(0.4, 0.2, 0.2);
	glRotatef(180.0f, 0.0f, 0.0f, 1.0f);
	glMultMatrixf(ribbonCore);
	glutSolidCube(0.4);
	glPopMatrix();

	//Ribbon Left
	glPushMatrix();
	glColor3f(0.9f, 0.9f, 0.9f);
	glTranslatef(-0.8f, 1.55f, 0.0f);
	glScalef(0.5, 0.15, 0.1);
	glRotatef(45.0f, 1.0f, 0.0f, 0.0f);
	glMultMatrixf(ribbonLeft); //Shear the matrix to bottom left
	glutSolidCube(0.8);
	glPopMatrix();

	//Ribbon Right
	glPushMatrix();
	glColor3f(0.9f, 0.9f, 0.9f); // Color for the hair
	glTranslatef(-0.552f, 1.925f, 0.0f);
	glScalef(0.15, 0.6, 0.1);
	glMultMatrixf(ribbonRight); //Shear the matrix to top right
	glRotatef(-60.0f, 0.0f, 0.0f, 1.0f);

	glutSolidCube(0.8);
	glPopMatrix();

	//Ribbon Top 
	glPushMatrix();
	glColor3f(0.2f, 0.2f, 0.2f);
	glTranslatef(-0.0025f, 1.09f, 0.275f);
	glScalef(0.0825, 0.1, 0.05);
	glRotatef(45.0f, 1.0f, 0.0f, 1.0f);
	glutSolidTorus(1.0, 7, 20, 20);
	glPopMatrix();
}

void drawHead()
{
	GLUquadric* quad = gluNewQuadric();
	glDisable(GL_LIGHTING);
	//Halo on top right
	glPushMatrix();
	glColor3f(0.73f, 0.0f, 0.41f);
	glTranslatef(0.3f, 2.25f, 0.0f);
	glScalef(0.04, 0.035, 0.035);
	glRotatef(90.0f, 1.0f, -1.0f, 1.0f);
	glutSolidTorus(1.0, 5, 20, 20); //Ribbon
	glPopMatrix();

	drawRibbon();

	drawEye();
	//head
	glPushMatrix();
	glColor3f(1.0f, 0.882f, 0.616f);
	glTranslatef(0.0f, 1.0f, 0.0f);
	glutSolidSphere(0.7, 20, 20);
	glPopMatrix();

	//hair base
	glPushMatrix();
	glColor3f(0.95f, 0.95f, 1.0f); // Color for the hair
	glTranslatef(0.0f, 1.15f, -0.05f); // Position the hemisphere
	drawHemisphere(0.8, 20, 20);
	glPopMatrix();

	//hair back
	glPushMatrix();
	glColor3f(0.95f, 0.95f, 1.0f); // Color for the hair
	glTranslatef(0.0f, 1.1f, -0.05f); // Position the hemisphere
	glRotatef(270.0f, 1.0f, 0.0f, 0.0f);
	drawHemisphere(0.78, 20, 20);
	glPopMatrix();

	//front eye covering bang
	glPushMatrix();
	glColor3f(0.95f, 0.95f, 1.0f); // Color for the hair
	glTranslatef(-0.22f, 1.05f, 0.662f);
	glScalef(0.5, 0.2, 0.1);
	glMultMatrixf(fronthair); //Shear the matrix inside
	glRotatef(-45.0f, 1.0f, 0.0f, 0.0f);
	glutSolidCube(0.9);
	glPopMatrix();

	//sidehair left
	glPushMatrix();
	glColor3f(0.95f, 0.95f, 1.0f); // Color for the hair
	glTranslatef(-0.65f, 0.825f, 0.1f);
	glScalef(0.12, 0.9, 0.625);
	glMultMatrixf(sidehair);//Shear the matrix inside
	glRotatef(-60.0f, 0.0f, 0.0f, 1.0f);
	glutSolidCube(0.9);
	glPopMatrix();

	//sidehair chunk left
	glPushMatrix();
	glColor3f(0.95f, 0.95f, 1.0f);
	glTranslatef(-0.5f, 0.8625f, 0.4f); // Cylinder position
	glRotatef(-90.0, 1.0, 0.0, 0.0); // Align with y-axis
	glMultMatrixf(sidehair2);
	glScalef(1.0f, 1.15f, 1.0f);
	gluCylinder(quad, 0.2, 0.2, 0.55, 32, 20);
	glPopMatrix();

	//sidehair right
	glPushMatrix();
	glColor3f(0.95f, 0.95f, 1.0f); // Color for the hair
	glTranslatef(0.65f, 0.825f, 0.1f);
	glScalef(0.12, 0.9, 0.5);
	glMultMatrixf(sidehair);//Shear the matrix inside to a top left angle
	glRotatef(60.0f, 0.0f, 0.0f, 1.0f);
	glutSolidCube(0.9);
	glPopMatrix();

	//sidehair chunk right
	glPushMatrix();
	glColor3f(0.95f, 0.95f, 1.0f);
	glTranslatef(0.425f, 1.395f, 0.45f); // Cylinder position
	glRotatef(90.0, 1.0, 0.0, 0.0); // Align with y-axis
	glScalef(1.3f, 1.0f, 1.0f);
	glMultMatrixf(sidehair2); //Shear the matrix inside to a top right angle
	gluCylinder(quad, 0.2, 0.2, 0.5, 32, 20);
	glPopMatrix();

	//Braid on left (Top)
	glPushMatrix();
	glColor3f(0.95f, 0.95f, 1.0f);
	glTranslatef(-0.55f, 0.725f, 0.5f);
	glScalef(0.8f, 1.5f, 0.8f);
	glutSolidSphere(0.1, 20, 20);
	glPopMatrix();

	//Braid on left (Middle)
	glPushMatrix();
	glColor3f(0.95f, 0.95f, 1.0f);
	glTranslatef(-0.55f, 0.5f, 0.5f);
	glScalef(0.8f, 1.5f, 0.8f);
	glutSolidSphere(0.075, 20, 20);
	glPopMatrix();

	//Braid on left (Bottom x2)
	glPushMatrix();
	glColor3f(0.95f, 0.95f, 1.0f);
	glTranslatef(-0.575f, 0.35f, 0.5f);
	glScalef(0.5f, 1.5f, 0.8f);
	glutSolidSphere(0.05, 20, 20);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.95f, 0.95f, 1.0f);
	glTranslatef(-0.525f, 0.35f, 0.5f);
	glScalef(0.5f, 1.5f, 0.8f);
	glutSolidSphere(0.05, 20, 20);
	glPopMatrix();

	//Halo on braid
	glPushMatrix();
	glColor3f(0.73f, 0.0f, 0.41f);
	glTranslatef(-0.55f, 0.35f, 0.5f);
	glScalef(0.03, 0.035, 0.035);
	glRotatef(120.0f, 1.0f, -1.0f, 1.0f);
	glutSolidTorus(0.3, 2.0, 20, 20);
	glPopMatrix();



	//backlong hair (top)
	glPushMatrix();

	glColor3f(0.95f, 0.95f, 1.0f);
	glTranslatef(0.0f, 0.15f, -0.875f); // Cylinder position
	glRotatef(-80.0, 1.0, 0.0, 0.0); // Tilt a bit away from y-axis
	glScalef(1.0f, 0.25f, 1.0f);
	gluCylinder(quad, 0.85, 0.5, 1.0, 32, 20);
	glPopMatrix();

	//backlong hair (bottom)
	glPushMatrix();
	glColor3f(0.95f, 0.95f, 1.0f);
	glTranslatef(0.0f, -1.83f, -0.975f); // Cylinder position
	glRotatef(-87.5, 1.0, 0.0, 0.0); // Tilt a bit away from y-axis
	glScalef(1.0f, 0.24f, 1.0f);
	gluCylinder(quad, 1.0, 0.84, 2.0, 32, 20);
	glPopMatrix();


	//smile
	glPushMatrix();
	glColor3f(0.0f, 0.0f, 0.0f); // Color for the smile
	glTranslatef(0.0f, 0.7f, 0.625f); // Position the smile
	glRotatef(206.0f, 1.0f, 0.0f, 0.0f);
	glScalef(0.5f, 0.5f, 1.0f);
	drawSmile();
	glPopMatrix();

	gluDeleteQuadric(quad);

}

void drawBodyBase() {
	GLUquadric* quad = gluNewQuadric();

	
	//neck
	glPushMatrix();
	glColor3f(1.0f, 0.882f, 0.616f);
	glTranslatef(0.0f, 0.2f, 0.05f); // Cylinder position
	glRotatef(-80.0, 1.0, 0.0, 0.0); // Tilt a bit away from y-axis 
	gluCylinder(quad, 0.15, 0.15, 0.4, 32, 20);
	glPopMatrix();

	//Cloth Top 0.04, 0.04, 0.25
	glEnable(GL_LIGHTING);
	glPushMatrix();
	glColor3f(0.04f, 0.04f, 0.25f);
	glTranslatef(0.0f, -0.16f, 0.0f); // Cylinder position
	glRotatef(-90.0, 1.0, 0.0, 0.0); // Align with y-axis
	glScalef(1.00f, 0.6f, 1.04f);
	gluCylinder(quad, 0.9, 0.2, 0.4, 32, 20);
	glPopMatrix();

	//Cloth Top Highlight 0.04, 0.04, 0.25
	glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f);
	glTranslatef(0.0f, -0.076f, 0.0f); // Cylinder position
	glRotatef(-90.0, 1.0, 0.0, 0.0); // Align with y-axis
	glScalef(1.00f, 0.6f, 1.0f);
	gluCylinder(quad, 0.765, 0.735, 0.025, 32, 20);
	glPopMatrix();

	//Cloth Middle
	glPushMatrix();
	glColor3f(0.04f, 0.04f, 0.25f);
	glTranslatef(0.0f, -1.25f, 0.0f); // Cylinder position
	glRotatef(-90.0, 1.0, 0.0, 0.0); // Align with y-axis
	glScalef(1.1f, 0.87f, 1.0f);
	gluCylinder(quad, 0.5, 0.635, 1.1, 32, 20);
	glPopMatrix();

	//Ribbon Middle
	glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f);
	glTranslatef(0.0f, -0.275f, 0.525f);
	glScalef(0.175f, 0.125f, 0.1f);
	glutSolidCube(1.0);
	glPopMatrix();

	//Ribbon Left Top
	glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f);
	glTranslatef(0.0325f, 0.006f, 0.05f);
	glScalef(1.2f, 1.0f, 0.75f);
	drawRightTriangle();
	glPopMatrix();

	//Ribbon Right Top
	glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f);
	glTranslatef(-0.04f, 0.006f, 1.025f);
	glScalef(1.2f, 1.0f, 0.75f);
	glRotatef(180, 0.0, -1.0, 0.0); //Flip the triangle 
	drawRightTriangle();
	glPopMatrix();

	//Ribbon black tie
	glPushMatrix();
	glColor3f(0.0f, 0.0f, 0.0f);
	glTranslatef(0.0f, -0.4f, 0.525f);
	glScalef(0.25f, 0.125f, 0.1f);
	glutSolidCube(1.0);
	glPopMatrix();

	//Ribbon bottom left
	glPushMatrix();
	glColor3f(0.95f, 0.95f, 1.0f);
	glTranslatef(-0.075f, -0.6f, 0.51f);
	glScalef(0.6f, 1.5f, 0.25f);
	glMultMatrixf(clothRibbon);
	glutSolidSphere(0.15, 20, 20);
	glPopMatrix();

	//Ribbon bottom right
	glPushMatrix();
	glColor3f(0.95f, 0.95f, 1.0f);
	glTranslatef(0.075f, -0.6f, 0.51f);
	glScalef(0.6f, 1.5f, 0.25f);
	glMultMatrixf(clothRibbon2);
	glutSolidSphere(0.15, 20, 20);
	glPopMatrix();


	//Dress
	glPushMatrix();
	glColor3f(0.02f, 0.02f, 0.15f);
	glTranslatef(0.0f, -2.225f, 0.0f); // Cylinder position
	glRotatef(-90.0, 1.0, 0.0, 0.0); // Align with y-axis
	glScalef(1.1f, 0.85f, 1.0f);
	gluCylinder(quad, 0.65, 0.55, 1.1, 32, 20);
	glPopMatrix();

	//Dress Outline
	glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f);
	glTranslatef(0.0f, -2.15f, 0.0f); // Cylinder position
	glRotatef(-90.0, 1.0, 0.0, 0.0); // Align with y-axis
	glScalef(1.1f, 0.85f, 1.0f);
	gluCylinder(quad, 0.6475, 0.64, 0.025, 32, 20);
	glPopMatrix();


	gluDeleteQuadric(quad);

}

void drawLeftArm() {
	GLUquadric* quad = gluNewQuadric();


	glTranslatef(-0.795f, -1.0525f, 0.05f);
	glRotatef((GLfloat)LeftHandRotation, 0.0, 0.0, 1.0);
	glTranslatef(0.795f, 1.0525f, -0.05f);


	//Left arm ball joint
	glPushMatrix();
	glColor3f(0.02f, 0.02f, 0.15f);
	glTranslatef(-0.795f, -1.0525f, 0.05f);
	glScalef(1.0f, 1.0f, 1.5f);
	glutSolidSphere(0.13, 20, 20);
	glPopMatrix();

	//Left arm lower
	glPushMatrix();
	glColor3f(0.02f, 0.02f, 0.15f);
	glTranslatef(-0.8325f, -1.5525f, 0.05f); // Cylinder position
	glRotatef(90.0, -1.0, 0.0, 0.0); // Align with y-axis
	glRotatef(5.0, 0.0, 1.0, 0.0);
	glScalef(1.0f, 1.5f, 1.0f);
	gluCylinder(quad, 0.12, 0.13, 0.5, 32, 20);
	glPopMatrix();

	//Left hand
	glDisable(GL_LIGHTING);

	glColor3f(1.0f, 0.882f, 0.616f);
	glTranslatef(-0.8325f, -1.6f, 0.05f);
	glPushMatrix();
	glScalef(1.0f, 1.0f, 1.5f);
	glutSolidSphere(0.16, 20, 20);
	glPopMatrix();

	gluDeleteQuadric(quad);
}

void drawRightArm() {
	GLUquadric* quad = gluNewQuadric();

	glTranslatef(0.795f, -1.0525f, 0.05f);
	glRotatef((GLfloat)RightHandRotation, 0.0, 0.0, 1.0);
	glTranslatef(-0.795f, 1.0525f, -0.05f);


	//Right arm ball joint
	glPushMatrix();
	glColor3f(0.02f, 0.02f, 0.15f);
	glTranslatef(0.795f, -1.0525f, 0.05f);
	glScalef(1.0f, 1.0f, 1.5f);
	glutSolidSphere(0.13, 20, 20);
	glPopMatrix();

	//Right arm lower
	glPushMatrix();
	glColor3f(0.02f, 0.02f, 0.15f);
	glTranslatef(0.8325f, -1.5525f, 0.05f); // Cylinder position
	glRotatef(90.0, -1.0, 0.0, 0.0); // Align with y-axis
	glRotatef(-5.0, 0.0, 1.0, 0.0);
	glScalef(1.0f, 1.5f, 1.0f);
	gluCylinder(quad, 0.12, 0.13, 0.5, 32, 20);
	glPopMatrix();

	//Right hand
	glDisable(GL_LIGHTING);
	glPushMatrix();
	glColor3f(1.0f, 0.882f, 0.616f);
	glTranslatef(0.8325f, -1.6f, 0.05f);
	glScalef(1.0f, 1.0f, 1.5f);
	glutSolidSphere(0.16, 20, 20);
	glPopMatrix();
	glEnable(GL_LIGHTING);

	gluDeleteQuadric(quad);
}

void drawHand()
{
	GLUquadric* quad = gluNewQuadric();

	//Left Arm upper
	glPushMatrix();
	glColor3f(0.02f, 0.02f, 0.15f);
	glTranslatef(-0.795f, -1.0525f, 0.05f); // Cylinder position
	glRotatef(90.0, -1.0, 0.0, 0.0); // Align with y-axis
	glRotatef(5.0, 0.0, 1.0, 0.0);
	glScalef(1.0f, 1.5f, 1.0f);
	gluCylinder(quad, 0.13, 0.16, 0.9, 32, 20);
	glPopMatrix();

	glPushMatrix(); //To make it so rotation doesn't affect the other arm
	drawLeftArm();
	glPopMatrix();

	//Right Arm upper
	glEnable(GL_LIGHTING);
	glPushMatrix();
	glColor3f(0.02f, 0.02f, 0.15f);
	glTranslatef(0.795f, -1.0525f, 0.05f); // Cylinder position
	glRotatef(90.0, -1.0, 0.0, 0.0); // Align with y-axis
	glRotatef(-5.0, 0.0, 1.0, 0.0);
	glScalef(1.0f, 1.5f, 1.0f);
	gluCylinder(quad, 0.13, 0.16, 0.9, 32, 20);
	glPopMatrix();

	drawRightArm();
	glPopMatrix(); //To disable rotation affecting others

	gluDeleteQuadric(quad);
}

void drawLeftLeg(){
	GLUquadric* quad = gluNewQuadric();

	//Left Leg Ball Joint
	glPushMatrix();
	glColor3f(0.02f, 0.02f, 0.15f);
	glTranslatef(-0.25f, -2.675f, 0.0f);
	glScalef(1.0f, 1.0f, 1.2f);
	glutSolidSphere(0.2, 20, 20);
	glPopMatrix();

	glTranslatef(-0.25f, -2.675f, 0.0f);
	glRotatef((GLfloat)LeftLegRotation, 1.0, 0.0, 0.0);
	glTranslatef(0.25f, 2.675f, 0.0f);

	//Left Lower Leg
	glPushMatrix();
	glColor3f(0.02f, 0.02f, 0.15f);
	glTranslatef(-0.25f, -3.275f, 0.0f); // Cylinder position
	glRotatef(-90.0, 1.0, 0.0, 0.0); // Align with y-axis
	glScalef(1.0f, 1.1f, 1.0f);
	gluCylinder(quad, 0.145, 0.2, 0.7, 32, 20);
	glPopMatrix();

	//Left Shoes
	glPushMatrix();
	glColor3f(0.0f, 0.0f, 0.0f);
	glTranslatef(-0.25f, -3.275f, 0.15f);
	glScalef(1.2f, 0.85f, 2.25f);
	glutSolidSphere(0.15, 20, 20);
	glPopMatrix();

	gluDeleteQuadric(quad);
}

void drawRightLeg(){
	GLUquadric* quad = gluNewQuadric();
	glPushMatrix();
	glColor3f(0.02f, 0.02f, 0.15f);
	glTranslatef(0.25f, -2.675f, 0.0f); // Cylinder position
	glRotatef(-90.0, 1.0, 0.0, 0.0); // Align with y-axis
	glScalef(1.0f, 1.2f, 1.0f);
	gluCylinder(quad, 0.2, 0.3, 1.5, 32, 20);
	glPopMatrix();

	//Right Leg Ball Joint
	glPushMatrix();
	glColor3f(0.02f, 0.02f, 0.15f);
	glTranslatef(0.25f, -2.675f, 0.0f);
	glScalef(1.0f, 1.0f, 1.2f);
	glutSolidSphere(0.2, 20, 20);
	glPopMatrix();

	glTranslatef(-0.25f, -2.675f, 0.0f);
	glRotatef((GLfloat)RightLegRotation, 1.0, 0.0, 0.0);
	glTranslatef(0.25f, 2.675f, 0.0f);

	//Right Lower Leg
	glPushMatrix();
	glColor3f(0.02f, 0.02f, 0.15f);
	glTranslatef(0.25f, -3.275f, 0.0f); // Cylinder position
	glRotatef(-90.0, 1.0, 0.0, 0.0); // Align with y-axis
	glScalef(1.0f, 1.1f, 1.0f);
	gluCylinder(quad, 0.145, 0.2, 0.7, 32, 20);
	glPopMatrix();

	//Right Shoes
	glPushMatrix();
	glColor3f(0.0f, 0.0f, 0.0f);
	glTranslatef(0.25f, -3.275f, 0.15f);
	glScalef(1.2f, 0.85f, 2.25f);
	glutSolidSphere(0.15, 20, 20);
	glPopMatrix();

	gluDeleteQuadric(quad);
}

void drawLegs() {
	GLUquadric* quad = gluNewQuadric();

	
	//Left Upper Leg
	glPushMatrix();
	glColor3f(0.02f, 0.02f, 0.15f);
	glTranslatef(-0.25f, -2.675f, 0.0f); // Cylinder position
	glRotatef(-90.0, 1.0, 0.0, 0.0); // Align with y-axis
	glScalef(1.0f, 1.2f, 1.0f);
	gluCylinder(quad, 0.2, 0.3, 1.5, 32, 20);
	glPopMatrix();

	glPushMatrix(); // Left leg
	drawLeftLeg();
	glPopMatrix();



	glPushMatrix(); // Right leg
	drawRightLeg();
	glPopMatrix();

	gluDeleteQuadric(quad);
}

void drawCharacter()
{

	glTranslatef(0.0, 0.7, 0.0);
	drawHead();
	drawBodyBase();

	glPushMatrix();
	glTranslatef(0.0f, 0.3f, 0.0f);
	glTranslatef(0.0f, -0.3f, 0.0f);
	drawHand();



	glPushMatrix();
	glTranslatef(0.0f, 0.3f, 0.0f);
	glTranslatef(0.0f, -0.3f, 0.0f);
	drawLegs();
	glPopMatrix();



}

void drawCloud(float cx, float cy, float cz) {
	glPushMatrix();
	glTranslatef(cx, cy, cz);
	glColor3f(1.0f, 1.0f, 1.0f); // White color for the cloud

	// Draw overlapping spheres to form a cloud
	glutSolidSphere(0.5, 20, 20); // Central sphere
	glTranslatef(0.6f, 0.2f, 0.0f);
	glutSolidSphere(0.4, 20, 20); // Right sphere
	glTranslatef(-1.2f, 0.0f, 0.0f);
	glutSolidSphere(0.4, 20, 20); // Left sphere
	glTranslatef(0.6f, 0.2f, 0.5f);
	glutSolidSphere(0.3, 20, 20); // Top sphere
	glTranslatef(0.0f, -0.4f, -1.0f);
	glutSolidSphere(0.3, 20, 20); // Bottom sphere

	glPopMatrix();
}
void init() {

	glDepthFunc(GL_LEQUAL);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHT1);
	glEnable(GL_NORMALIZE);

	glClearColor(0.7, 0.7, 0.7, 1.0);
	glColor3f(0.0, 1.0, 0.0);
}

void computePos(float deltaMove, float deltaStrafe, float deltaMoveY)
{
	x += deltaMove * lx * 0.1f;
	z += deltaMove * lz * 0.1f;
	x += deltaStrafe * -lz * 0.1f;
	z += deltaStrafe * lx * 0.1f;
	y += deltaMoveY * 0.1f;
}


void renderScene(void)
{
	if (deltaMove || deltaStrafe || deltaMoveY)
		computePos(deltaMove, deltaStrafe, deltaMoveY);

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glLoadIdentity();
	gluLookAt(x, y, z,
		x + lx, y, z + lz,
		0.0f, 1.0f, 0.0f);

	GLfloat ambientColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambientColor);

	
	GLfloat lightColor0[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // add light to the left of top part
	GLfloat lightPos0[] = { -2.5f, 1.0f, 4.0f, 1.0f }; //Positional
	glLightfv(GL_LIGHT0, GL_DIFFUSE, lightColor0);
	glLightfv(GL_LIGHT0, GL_POSITION, lightPos0);

	
	GLfloat lightColor1[] = { 0.75, 0.75f, 0.75f, 1.0f }; // add light to the right and bottom part
	GLfloat lightPos1[] = { 1.0f, -2.0f, 2.5f, 0.0f }; //Directional
	glLightfv(GL_LIGHT1, GL_DIFFUSE, lightColor1);
	glLightfv(GL_LIGHT1, GL_POSITION, lightPos1);
	
	
	

	for (int i = -3; i < 3; i++)
		for (int j = -3; j < 3; j++) {
			glPushMatrix();
			glScalef(4.0, 4.0, 4.0);
			glTranslatef(0.0, -6.0, 0.0);
			drawCloud(i * 10.0, 10.0, j * 10.0f);
			glPopMatrix();
		}

	drawCharacter();

	//ground
	glDisable(GL_LIGHTING);
	glColor3f(0.1f, 0.85f, 0.35f);
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0);  glVertex3f(-100.0f, -4.0f, -100.0f);
	glTexCoord2f(1, 0);	 glVertex3f(-100.0f, -4.0f, 100.0f);
	glTexCoord2f(1, 1);	 glVertex3f(100.0f, -4.0f, 100.0f);
	glTexCoord2f(0, 1);	 glVertex3f(100.0f, -4.0f, -100.0f);
	glEnd();

	glFlush();
	glutSwapBuffers();

}

void pressKey(int key, int xx, int yy)	
{
	switch (key)
	{
	case GLUT_KEY_UP: deltaMove = 0.16f; break;
	case GLUT_KEY_DOWN: deltaMove = -0.16f; break;
	case GLUT_KEY_LEFT: deltaStrafe = -0.16f; break;
	case GLUT_KEY_RIGHT: deltaStrafe = 0.16f; break;
	case GLUT_KEY_PAGE_UP: deltaMoveY = 0.12f; break;
	case GLUT_KEY_PAGE_DOWN: deltaMoveY = -0.12f; break;
	}
}

void releaseKey(int key, int x, int y)
{
	switch (key)
	{
	case GLUT_KEY_UP:
	case GLUT_KEY_DOWN:
		deltaMove = 0;
		break;
	case GLUT_KEY_LEFT:
	case GLUT_KEY_RIGHT:
		deltaStrafe = 0;
		break;
	case GLUT_KEY_PAGE_UP:
	case GLUT_KEY_PAGE_DOWN:
		deltaMoveY = 0;
		break;
	
	}
}

void mouseMove(int x, int y)
{
	if (xOrigin >= 0)
	{
		deltaAngle = (x - xOrigin) * 0.004f;

		lx = sin(angle + deltaAngle);
		lz = -cos(angle + deltaAngle);
	}

	if (yOrigin >= 0)
	{
		y += (y - yOrigin) * 0.02f;
		yOrigin = y;
	}
}

void mouseButton(int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON)
	{
		if (state == GLUT_UP)
		{
			angle += deltaAngle;
			xOrigin = -1;
			yOrigin = -1;
		}
		else
		{
			xOrigin = x;
			yOrigin = y;
		}
	}
}

void processNormalKeys(unsigned char key, int x, int y) {
	switch (key) {
	case 'z': // Disable lighting
	case 'Z': {
		drawCharacter();
		glDisable(GL_LIGHTING);
		glDisable(GL_LIGHT0);
		glDisable(GL_LIGHT1);
		glutPostRedisplay();
		break;
	}

	case 'x': // Enable lighting
	case 'X':
		glEnable(GL_LIGHTING);
		glEnable(GL_LIGHT0);
		glEnable(GL_LIGHT1);
		drawCharacter();
		glutPostRedisplay();
		break;

		// Retract left hand back
	case 'p':
		if (LeftHandRotation < -1) {
			LeftHandRotation = (LeftHandRotation + 5) % 360;
			glutPostRedisplay();
			break;
		}
		break;

		// Lift left hand up
	case 'P':
		if (LeftHandRotation >= -125) {
			LeftHandRotation = (LeftHandRotation - 5) % 360;
			glutPostRedisplay();
			break;
		}
		break;

		// Lift right hand up
	case 'o':
		if (RightHandRotation < 125) {
			RightHandRotation = (RightHandRotation + 5) % 360;
			glutPostRedisplay();
			break;
		}
		break;

		// Retract right hand back
	case 'O':
		if (RightHandRotation > -1) {
			RightHandRotation = (RightHandRotation - 5) % 360;
			glutPostRedisplay();
			break;
		}
		break;

		//Move Left Leg backward
	case 'i':
		if (LeftLegRotation < 60) {
			LeftLegRotation = (LeftLegRotation + 5) % 360;
			glutPostRedisplay();
			break;
		}
		break;

		//Move Left Leg forward
	case 'I':
		if (LeftLegRotation > -45) {
			LeftLegRotation = (LeftLegRotation - 5) % 360;
			glutPostRedisplay();
			break;
		}
		break;

		//Move Right Leg backward
	case 'u':
		if (RightLegRotation < 60) {
			RightLegRotation = (RightLegRotation + 5) % 360;
			glutPostRedisplay();
			break;
		}
		break;

		//Move Right Leg forward
	case 'U':
		if (RightLegRotation > -45) {
			RightLegRotation = (RightLegRotation - 5) % 360;
			glutPostRedisplay();
			break;
		}
		break;
	}

}



int main(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowPosition(200, 100);
	glutInitWindowSize(600, 400);
	glutCreateWindow("Plana");
	init();
	createMenu();
	glClearColor(0.5f, 0.8f, 1.0, 0.5);
	glutDisplayFunc(renderScene);
	glutReshapeFunc(changeSize);
	glutIdleFunc(renderScene);



	IDquadric = gluNewQuadric();

	glutIgnoreKeyRepeat(1);

	glutKeyboardFunc(processNormalKeys);
	glutSpecialFunc(pressKey);
	glutSpecialUpFunc(releaseKey);

	glutMouseFunc(mouseButton);
	glutMotionFunc(mouseMove);

	glEnable(GL_DEPTH_TEST);

	glutMainLoop();

	return 0;
}

