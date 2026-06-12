#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <string>
#include <iostream>
#include <fstream>
#include <sstream>

#include "Renderer.h"

#include "IndexBuffer.h"
#include "VertexBuffer.h"
#include "VertexArray.h"
#include "Shader.h"
#include "VertexBufferLayout.h"
#include "Texture.h"


int main(void)
{
    GLFWwindow* window;
	
    /* Initialize the library */
    if (!glfwInit())
        return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(640, 480, "OpenGL", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); //enable vsync


    if (glewInit() != GLEW_OK) {
        std::cout << "Glew didnt work" << std::endl;
    }
    std::cout << "Glew version: " << glewGetString(GLEW_VERSION) << " GL Version "<<glGetString(GL_VERSION)<<std::endl;
    {
        float positions[] = {
                -0.5f, -0.5f,0.0f, 0.0f, //0
                0.5f, -0.5f, 1.0f, 0.0f, //1
                0.5f, 0.5f, 1.0f, 1.0f,  //2
                -0.5f,0.5f, 0.0f, 1.0f, //3
        };

        unsigned int indices[6] = {
                0,1,2,
                2,3,0
        };
         


        VertexArray va;
        VertexBuffer vb(positions, sizeof(positions));

        VertexBufferLayout layout;
		layout.Push<float>(2); //x, y
        layout.Push<float>(2); //texture coords
		va.AddBuffer(vb, layout);

        IndexBuffer ib(indices, 6);


        //index, num of compoenents, type of data, normalized, stride amount of bytes
        //between each vertex, 

        //vertex shader -> fragment shader -> image on screen
        //vertex shader gets called for each vertex, tells gpu where in window is this vertex
        //provides sum kind of transformation to the vertex, and passes data to the fragment shader
        //frag shader or pixel shader gets called for each pixel
        //determines the color of the pixel
		Shader shader("res/shaders/Basic.shader");
        shader.Bind();
		//shader.SetUniform4f("u_Color", 0.8f, 0.3f, 0.8f, 1.0f);


		Texture texture("res/textures/image1.jpg");
        texture.Bind();
        shader.SetUniform1i("u_Texture", 0);
        
        //std::cout << "VERTEX" << std::endl;
        //std::cout << source.VertexSource << std::endl;
        //std::cout << "FRAGMENT" << std::endl;
        //std::cout << source.FragmentSource << std::endl;
        float r = 0.0f;
        float increment = 0.05f;
        float i = 0.05f;
        float t = 0.0f;

        //clear everything
        GLCall(glBindVertexArray(0)); //stop vbo recording
        GLCall(glUseProgram(0));
        vb.Unbind();
        ib.Unbind();

        Renderer renderer;

        /* Loop until the user closes the window */
        while (!glfwWindowShouldClose(window))
        {
            /* Render here */
            renderer.Clear();

            shader.Bind();
			//shader.SetUniform4f("u_Color", r, 0.3f, 0.8f, 1.0f);
            shader.SetUniform1f("u_Offset", t); //for each frame u send info from cpu to gpu

            renderer.Draw(va, ib, shader);

            if (t > 1.05f) {
                i = -0.05f;
            }
            else if (t < -1.05f) {
                i = 0.05f;
            }

            t += i;
            if (r > 1.0f) {
                increment = -0.05f;
            }
            else if (r < 0.0f) {
                increment = 0.05f;
            }

            r += increment;
            // glDrawArrays(GL_TRIANGLES,0, 6);
            /* Swap front and back buffers */
            glfwSwapBuffers(window);

            /* Poll for and process events */
            glfwPollEvents();
        }

    }
    glfwTerminate();
    return 0;
}