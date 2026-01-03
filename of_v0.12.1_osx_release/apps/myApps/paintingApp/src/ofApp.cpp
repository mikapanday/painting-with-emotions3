#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup(){
    ofSetBackgroundColor(20, 25, 35); // Deep, uncertain blue-black
    ofSetCircleResolution(100);
    currentPage = 1; // Start at Page 1 as requested
    pos.set(ofGetWidth()/2, ofGetHeight()/2);
    skepticism = 0.8;
    time = 0;
    
    // Page 1: Initialize "uncertain thoughts"
    for(int i=0; i<15; i++){
        thoughts.push_back(ofVec2f(ofRandom(-50, 50), ofRandom(-50, 50)));
    }

    // Page 2: Curiosity and Wonder Setup
    curiousPos.set(ofGetWidth()/2, ofGetHeight()/2);
    for(int i=0; i<40; i++){
        magicParticles.push_back(ofVec3f(ofRandom(ofGetWidth()), ofRandom(ofGetHeight()), ofRandom(2, 6)));
    }

    // Page 3: Grief Setup
    for(int i=0; i<100; i++){
        raindrops.push_back(ofVec2f(ofRandom(ofGetWidth()), ofRandom(ofGetHeight())));
    }
    
    // Create an irregular stone shape
    stonePath.setFilled(true);
    stonePath.setFillColor(ofColor(40, 40, 50));
    float centerX = ofGetWidth()/2;
    float centerY = ofGetHeight() - 150;
    for(int i=0; i<10; i++){
        float angle = i * TWO_PI / 10.0;
        float r = ofRandom(80, 120);
        if(i == 0) stonePath.moveTo(centerX + cos(angle)*r, centerY + sin(angle)*r);
        else stonePath.lineTo(centerX + cos(angle)*r, centerY + sin(angle)*r);
    }
    stonePath.close();

    // Page 4: Universe of Play Setup
    light.setup();
    light.setPosition(200, 300, 400);
    for(int i=0; i<30; i++){
        ofMesh m;
        int type = ofRandom(3);
        if(type == 0) m = ofBoxPrimitive(ofRandom(20, 50), ofRandom(20, 50), ofRandom(20, 50)).getMesh();
        else if(type == 1) m = ofSpherePrimitive(ofRandom(15, 30), 12).getMesh();
        else m = ofIcoSpherePrimitive(ofRandom(15, 30), 1).getMesh();
        
        playShapes.push_back(m);
        shapePos.push_back(ofVec3f(ofRandom(-400, 400), ofRandom(-400, 400), ofRandom(-400, 400)));
        shapeColors.push_back(ofColor::fromHsb(ofRandom(255), 180, 240));
    }

    // Page 5: The Sublime of Reality Setup
    sublimeMesh.setMode(OF_PRIMITIVE_LINES);
    float goldenAngle = 137.507764; // The Phi-based angle
    int numPoints = 8000;
    
    for(int i=0; i<numPoints; i++){
        float t = (float)i / numPoints;
        float angle = i * ofDegToRad(goldenAngle);
        float radius = 500 * sqrt(t);
        
        // Spiraling up and out in a shell-like architecture
        float x = cos(angle) * radius;
        float z = sin(angle) * radius;
        float y = -300 + 600 * t + 50 * sin(angle * 0.1); // Vertical expansion
        
        sublimeMesh.addVertex(ofVec3f(x, y, z));
        
        // Color palette: Ultramarine to Divine Gold
        ofColor c1(18, 38, 75);  // Deep Renaissance Blue
        ofColor c2(218, 165, 32); // Divine Gold
        ofColor color = c1.getLerped(c2, t + 0.2 * sin(time + i * 0.01));
        sublimeMesh.addColor(color);
        
        // Add connections to create "Architectural Ribs"
        if(i > 20){
            sublimeMesh.addIndex(i);
            sublimeMesh.addIndex(i-20); // Connect to previous revolution
        }
    }
    
    finaleLight.setPointLight();
    finaleLight.setDiffuseColor(ofColor(255, 240, 200));
    finaleLight.setSpecularColor(ofColor(255, 255, 255));
    
    finaleMaterial.setShininess(120);
    finaleMaterial.setSpecularColor(ofColor(255, 255, 255, 255));

    // Page 6: The Absurd Setup
    tex1.load("surreal1.jpg");
    tex2.load("surreal2.jpg");
    tex3.load("surreal3.jpg");
    
    absurdSphere.set(100, 20);
    absurdBox.set(150);
    
    for(int i=0; i<10; i++){
        absurdPositions.push_back(ofVec3f(ofRandom(-300, 300), ofRandom(-300, 300), ofRandom(-300, 300)));
        absurdVelocities.push_back(ofVec3f(ofRandom(-2, 2), ofRandom(-2, 2), ofRandom(-2, 2)));
    }
}

//--------------------------------------------------------------
void ofApp::update(){
    time += 0.01;
    
    if(currentPage == 1){
        // Skepticism update
        float driftX = ofMap(ofNoise(time * 0.5, 100), 0, 1, -2, 2);
        float driftY = ofMap(ofNoise(time * 0.5, 200), 0, 1, -2, 2);
        pos += ofVec2f(driftX, driftY);
        pos.x = ofClamp(pos.x, 100, ofGetWidth()-100);
        pos.y = ofClamp(pos.y, 100, ofGetHeight()-100);
        for(int i=0; i<thoughts.size(); i++){
            float angle = time * 2.0 + i * 0.5;
            float radius = 60 + 20 * ofNoise(time, i);
            thoughts[i].x = cos(angle) * radius;
            thoughts[i].y = sin(angle) * radius;
        }
    } else if(currentPage == 2){
        // Curiosity update
        curiousPos.x += (ofGetMouseX() - curiousPos.x) * 0.05;
        curiousPos.y += (ofGetMouseY() - curiousPos.y) * 0.05;
        for(int i=0; i<magicParticles.size(); i++){
            magicParticles[i].y -= ofRandom(0.1, 0.5);
            if(magicParticles[i].y < -20) magicParticles[i].y = ofGetHeight() + 20;
            float dist = ofDist(curiousPos.x, curiousPos.y, magicParticles[i].x, magicParticles[i].y);
            if(dist < 150){
                magicParticles[i].z = ofMap(dist, 0, 150, 8, 2);
            }
        }
    } else if(currentPage == 3){
        // Grief update
        for(auto &r : raindrops){
            r.y += 0.5;
            if(r.y > ofGetHeight()) r.y = -10;
        }
        if(ofGetFrameNum() % 60 == 0){
            echoes.push_back({ofVec2f(ofRandom(ofGetWidth()), ofRandom(ofGetHeight())), 0});
        }
        for(int i=echoes.size()-1; i>=0; i--){
            echoes[i].second += 0.5;
            if(echoes[i].second > 100) echoes.erase(echoes.begin() + i);
        }
    } else if(currentPage == 4){
        // Play update
        for(int i=0; i<shapePos.size(); i++){
            shapePos[i].y += sin(time * 2 + i) * 2;
            shapePos[i].x += cos(time * 1.5 + i) * 1;
        }
    } else if(currentPage == 5){
        // Finale update
        finaleRotation += 0.1;
        for(int i=0; i<sublimeMesh.getNumColors(); i++){
            float t = (float)i / sublimeMesh.getNumVertices();
            ofColor c1(18, 38, 75);
            ofColor c2(255, 215, 100);
            float pulse = sin(time * 0.5 + t * 5.0);
            sublimeMesh.setColor(i, c1.getLerped(c2, ofMap(pulse, -1, 1, 0.1, 0.9)));
        }
    } else if(currentPage == 6){
        // Absurd update
        for(int i=0; i<absurdPositions.size(); i++){
            absurdPositions[i] += absurdVelocities[i] * (1.0 + sin(time * 5));
            if(absurdPositions[i].x > 500 || absurdPositions[i].x < -500) absurdVelocities[i].x *= -1.1;
            if(absurdPositions[i].y > 500 || absurdPositions[i].y < -500) absurdVelocities[i].y *= -1.1;
            if(absurdPositions[i].z > 500 || absurdPositions[i].z < -500) absurdVelocities[i].z *= -1.1;
            if(ofRandom(1) > 0.995) absurdPositions[i] = ofVec3f(ofRandom(-300, 300), ofRandom(-300, 300), ofRandom(-300, 300));
        }
    }
}

//--------------------------------------------------------------
void ofApp::draw(){
    ofEnableAlphaBlending();
    
    if(currentPage == 1){
        ofSetBackgroundColor(20, 25, 35);
        ofPushMatrix();
        ofTranslate(pos);
        for(int i=0; i<5; i++){
            float offset = ofNoise(time, i) * 10;
            ofSetColor(100, 120, 150, 40);
            ofDrawTriangle(-40 - offset, 120, 40 + offset, 120, 0, 0);
        }
        ofSetColor(180, 190, 210);
        ofDrawCircle(0, -20, 35);
        float eyeWidth = 15;
        float eyeHeight = 2 + 1 * ofNoise(time * 10);
        float eyeLook = ofMap(ofNoise(time * 0.2), 0, 1, -5, 5);
        ofSetColor(30, 30, 40);
        ofDrawRectangle(-18 + eyeLook, -25, eyeWidth, eyeHeight);
        ofDrawRectangle(3 + eyeLook, -25, eyeWidth, eyeHeight);
        ofSetColor(255, 255, 255, 150);
        for(auto t : thoughts){
            ofDrawCircle(t.x, t.y - 20, 1.5);
            if(ofRandom(1) > 0.98){
                ofDrawBitmapString("?", t.x + 5, t.y - 20);
            }
        }
        ofSetColor(200, 220, 255, 20);
        ofDrawCircle(0, -20, 45 + 10 * ofNoise(time));
        ofPopMatrix();
        ofSetColor(255, 255, 255, 100);
        ofDrawBitmapString("ENTITY STATE: PERSISTENT SKEPTICISM", 20, 30);
        ofDrawBitmapString("FUTURE OUTLOOK: UNCERTAIN / ANALYSIS IN PROGRESS", 20, 50);
    } else if(currentPage == 2){
        ofSetBackgroundColor(10, 10, 25);
        for(auto p : magicParticles){
            float noiseVal = ofNoise(p.x * 0.01, p.y * 0.01, time);
            ofSetColor(255, 200 + 55 * noiseVal, 100 + 155 * noiseVal, 180);
            ofDrawCircle(p.x, p.y, p.z);
            ofSetColor(255, 220, 150, 30);
            ofDrawCircle(p.x, p.y, p.z * 3);
        }
        ofPushMatrix();
        ofTranslate(curiousPos);
        ofSetColor(255, 255, 255, 200);
        ofDrawCircle(0, 0, 20);
        for(int i=0; i<3; i++){
            ofSetColor(255, 240, 150, 40);
            ofDrawCircle(0, 0, 25 + i * 10 + 5 * sin(time * 3));
        }
        ofSetColor(50, 50, 100);
        ofDrawCircle(-7, -5, 4);
        ofDrawCircle(7, -5, 4);
        ofSetColor(255);
        ofDrawCircle(-7, -6, 1.5);
        ofDrawCircle(7, -6, 1.5);
        ofNoFill();
        ofSetLineWidth(2);
        for(int i=0; i<4; i++){
            float angle = ofDegToRad(45 + i * 30 + 10 * sin(time * 2 + i));
            ofSetColor(255, 230, 180, 100);
            ofDrawLine(0, 0, cos(angle) * 40, sin(angle) * 40);
        }
        ofFill();
        ofPopMatrix();
        ofSetColor(255, 255, 200, 150);
        ofDrawBitmapString("EMOTION: PURE CURIOSITY", 20, 30);
        ofDrawBitmapString("STATE: DISCOVERING MAGIC IN THE MUNDANE", 20, 50);
    } else if(currentPage == 3){
        ofSetBackgroundColor(15, 15, 20);
        stonePath.draw();
        ofSetColor(100, 100, 120, 80);
        for(auto r : raindrops){
            ofDrawLine(r.x, r.y, r.x, r.y + 5);
        }
        ofNoFill();
        for(auto e : echoes){
            float alpha = ofMap(e.second, 0, 100, 100, 0);
            ofSetColor(150, 150, 200, alpha);
            ofDrawCircle(e.first.x, e.first.y, e.second * 2);
        }
        ofFill();
        ofSetColor(180, 180, 200, 120);
        ofDrawBitmapString("EMOTION: GRIEF", 20, 30);
        ofDrawBitmapString("STATE: THE WEIGHT OF WHAT REMAINS", 20, 50);
    } else if(currentPage == 4){
        ofSetBackgroundColor(255, 240, 245);
        ofEnableDepthTest();
        ofEnableLighting();
        light.enable();
        cam.begin();
        for(int i=0; i<playShapes.size(); i++){
            ofPushMatrix();
            ofTranslate(shapePos[i]);
            ofRotateDeg(time * 50 + i * 10, 1, 1, 0);
            ofSetColor(shapeColors[i]);
            playShapes[i].draw();
            ofPopMatrix();
        }
        cam.end();
        light.disable();
        ofDisableLighting();
        ofDisableDepthTest();
        ofSetColor(255, 105, 180, 200);
        ofDrawBitmapString("EMOTION: PURE PLAY", 20, 30);
        ofDrawBitmapString("STATE: A UNIVERSE OF ENDLESS BOUNCE", 20, 50);
    } else if(currentPage == 5){
        ofSetBackgroundColor(5, 5, 15);
        ofEnableDepthTest();
        ofEnableLighting();
        finaleLight.enable();
        finaleLight.setPosition(500 * sin(time), 200, 500 * cos(time));
        cam.begin();
        ofRotateYDeg(finaleRotation);
        finaleMaterial.begin();
        ofSetLineWidth(1);
        sublimeMesh.draw();
        ofSetColor(255, 255, 255, 200);
        ofDrawSphere(0, 0, 0, 10 + 5 * sin(time * 5));
        finaleMaterial.end();
        cam.end();
        finaleLight.disable();
        ofDisableLighting();
        ofDisableDepthTest();
        ofSetColor(218, 165, 32, 220);
        ofDrawBitmapString("THE FINALE: THE SUBLIME OF REALITY", 20, 30);
        ofDrawBitmapString("CONCEPT: MATHEMATICAL DIVINITY (PHI ARCHITECTURE)", 20, 50);
        ofDrawBitmapString("STATE: WHERE GEOMETRY MEETS THE INFINITE", 20, 70);
    } else if(currentPage == 6){
        ofSetBackgroundColor(ofRandom(50), ofRandom(50), ofRandom(50));
        ofEnableDepthTest();
        cam.begin();
        ofPushMatrix();
        ofTranslate(200 * sin(time * 2), 200 * cos(time * 3), 0);
        ofRotateDeg(time * 200, 1, 0, 1);
        ofSetColor(255);
        tex3.getTexture().bind();
        absurdBox.draw();
        tex3.getTexture().unbind();
        ofPopMatrix();
        for(int i=0; i<absurdPositions.size(); i++){
            ofPushMatrix();
            ofTranslate(absurdPositions[i]);
            ofRotateDeg(time * 100, 0, 1, 0);
            ofSetColor(255);
            if(i % 2 == 0) tex1.getTexture().bind();
            else tex2.getTexture().bind();
            absurdSphere.draw();
            if(i % 2 == 0) tex1.getTexture().unbind();
            else tex2.getTexture().unbind();
            ofPopMatrix();
        }
        cam.end();
        ofDisableDepthTest();
        ofSetColor(ofRandom(255), ofRandom(255), ofRandom(255));
        ofDrawBitmapString("EXPERIENCE: THE ABSURD", 20 + 50 * sin(time*10), 30 + 50 * cos(time*11));
        ofDrawBitmapString("LOGIC: FAILED / PHYSICS: BROKEN", ofGetWidth()-300, 50 + 200 * sin(time));
        ofDrawBitmapString("DADA IS NOT ART", ofGetWidth()/2 + 100 * sin(time*2), ofGetHeight()-100);
    } else {
        ofSetBackgroundColor(20, 25, 35);
        ofSetColor(255, 255, 255, 50);
        ofDrawBitmapString("BLANK CANVAS - READY FOR POPULATION", ofGetWidth()/2 - 120, ofGetHeight()/2);
    }

    drawNavigation();
    ofDisableAlphaBlending();
}

//--------------------------------------------------------------
void ofApp::drawNavigation(){
    int margin = 20;
    int btnWidth = 80;
    int btnHeight = 40;
    int yPos = ofGetHeight() - btnHeight - margin;

    if(currentPage > 1){
        ofSetColor(200, 200, 200, 150);
        ofDrawRectangle(margin, yPos, btnWidth, btnHeight);
        ofSetColor(0);
        ofDrawBitmapString("< BACK", margin + 15, yPos + 25);
    }

    ofSetColor(200, 200, 200, 150);
    ofDrawRectangle(ofGetWidth() - btnWidth - margin, yPos, btnWidth, btnHeight);
    ofSetColor(0);
    ofDrawBitmapString("NEXT >", ofGetWidth() - btnWidth - margin + 15, yPos + 25);

    ofSetColor(255, 255, 255, 150);
    string pageStr = "PAGE " + ofToString(currentPage);
    ofDrawBitmapString(pageStr, ofGetWidth()/2 - 25, yPos + 25);
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){
    if(key == OF_KEY_RIGHT){
        currentPage++;
    } else if(key == OF_KEY_LEFT && currentPage > 1){
        currentPage--;
    }
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){
    int margin = 20;
    int btnWidth = 80;
    int btnHeight = 40;
    int yPos = ofGetHeight() - btnHeight - margin;

    if(currentPage > 1){
        if(x >= margin && x <= margin + btnWidth && y >= yPos && y <= yPos + btnHeight){
            currentPage--;
        }
    }

    if(x >= ofGetWidth() - btnWidth - margin && x <= ofGetWidth() - margin && y >= yPos && y <= yPos + btnHeight){
        currentPage++;
    }
}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}