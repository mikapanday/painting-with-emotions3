#pragma once

#include "ofMain.h"

class ofApp : public ofBaseApp{
	public:
		void setup();
		void update();
		void draw();
		
		void keyPressed(int key);
		void keyReleased(int key);
		void mouseMoved(int x, int y);
		void mouseDragged(int x, int y, int button);
		void mousePressed(int x, int y, int button);
		void mouseReleased(int x, int y, int button);
		void mouseEntered(int x, int y);
		void mouseExited(int x, int y);
		void windowResized(int w, int h);
		void dragEvent(ofDragInfo dragInfo);
        void gotMessage(ofMessage msg);

        int currentPage;
        void drawNavigation();
        
        // Page 1: Persistent Skepticism
        ofVec2f pos;
        float skepticism;
        vector<ofVec2f> thoughts;
        float time;

        // Page 2: Curiosity and Wonder
        ofVec2f curiousPos;
        vector<ofVec3f> magicParticles; // x, y, size
        float wonderLevel;

        // Page 3: Grief
        vector<ofVec2f> raindrops;
        vector<pair<ofVec2f, float>> echoes; // position and age
        ofPath stonePath;

        // Page 4: Universe of Play (3D)
        ofEasyCam cam;
        vector<ofMesh> playShapes;
        vector<ofVec3f> shapePos;
        vector<ofColor> shapeColors;
        ofLight light;

        // Page 5: The Sublime of Reality (Grand Finale)
        ofVboMesh sublimeMesh;
        ofLight finaleLight;
        ofMaterial finaleMaterial;
        float finaleRotation;

        // Page 6: The Absurd (3D + Textures)
        ofImage tex1, tex2, tex3;
        ofSpherePrimitive absurdSphere;
        ofBoxPrimitive absurdBox;
        vector<ofVec3f> absurdPositions;
        vector<ofVec3f> absurdVelocities;
};
