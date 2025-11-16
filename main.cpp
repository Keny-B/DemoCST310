// Project 8: Simple Demo Scene - "Nonlinear Lissajous Galaxy"
// Keny Beauzile - CST-310 Computer Graphics - Instructor: Ricardo Citro
// Linux / Ubuntu + OpenGL + GLFW single-file demo (< 100 lines of C++/OpenGL)
// Animated 3D point-cloud on a nonlinear torus-like Lissajous surface.

#include <GLFW/glfw3.h>
#include <cmath>

int main() {
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,1);
    GLFWwindow* win = glfwCreateWindow(800,600,"Project 8 - Lissajous Galaxy",nullptr,nullptr);
    if (!win) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(win);
    glEnable(GL_DEPTH_TEST);
    glPointSize(2.0f);
    glClearColor(0.02f,0.02f,0.05f,1.0f); // dark blue space background

    const int Nu=96,Nv=24; // resolution of the parametric surface
    while(!glfwWindowShouldClose(win)) {
        float t = (float)glfwGetTime();
        int w,h; glfwGetFramebufferSize(win,&w,&h);
        glViewport(0,0,w,h);

        glMatrixMode(GL_PROJECTION); glLoadIdentity();
        float aspect = (float)w/(float)h, s=2.2f;
        glOrtho(-s*aspect,s*aspect,-s,s,1.0f,10.0f); // simple orthographic camera

        glMatrixMode(GL_MODELVIEW); glLoadIdentity();
        glTranslatef(0.0f,0.0f,-4.0f);
        glRotatef(t*10.0f,0.3f,1.0f,0.2f); // slow orbit around the galaxy

        glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

        glBegin(GL_POINTS);
        for(int i=0;i<Nu;++i){
            float u = (float)i/Nu*6.2831853f; // 0..2π
            for(int j=0;j<Nv;++j){
                float v = (float)j/Nv*6.2831853f;
                float R = 1.0f+0.3f*sinf(2*u+0.5f*sinf(t)); // major radius (nonlinear in u,t)
                float r = 0.25f+0.1f*sinf(3*v+t);          // minor radius (nonlinear in v,t)
                float cu = cosf(u+0.3f*sinf(t)), su = sinf(u+0.3f*sinf(t));
                float cv = cosf(v+t), sv = sinf(v+t);
                float x = (R+r*cv)*cu;
                float y = 0.3f*sinf(2*u-t)+r*sv;          // vertical wobble
                float z = (R+r*cv)*su;

                float cr = 0.5f+0.5f*sinf(u+v+t);
                float cg = 0.5f+0.5f*sinf(0.5f*u-1.5f*t);
                float cb = 0.5f+0.5f*cosf(2.0f*v+t);      // smooth RGB cycling
                glColor3f(cr,cg,cb);
                glVertex3f(x,y,z);
            }
        }
        glEnd();

        glfwSwapBuffers(win);
        glfwPollEvents();
        if(glfwGetKey(win,GLFW_KEY_ESCAPE)==GLFW_PRESS) glfwSetWindowShouldClose(win,1);
    }
    glfwTerminate();
    return 0;
}
