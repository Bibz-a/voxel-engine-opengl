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

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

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
    window = glfwCreateWindow(960, 540, "OpenGL", NULL, NULL);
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
                380.0f, 170.0f, 0.0f, 0.0f, //0
                580.0f, 150.0f, 1.0f, 0.0f, //1
                580.0f,370.0f, 1.0f, 1.0f,  //2
                380.0f,370.0f, 0.0f, 1.0f, //3
        };

        unsigned int indices[6] = {
                0,1,2,
                2,3,0
        };
         
		GLCall(glEnable(GL_BLEND));
        GLCall(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));
        GLCall(glBlendEquation(GL_FUNC_ADD));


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


		glm::mat4 proj = glm::ortho(0.0f, 960.0f, 0.0f, 540.0f,  -1.0f, 1.0f); //projection matrix

		Texture texture("res/textures/image1.png");
        texture.Bind();
        shader.SetUniform1i("u_Texture", 0);
        shader.SetUniformMat4f("u_MVP", proj);
        //std::cout << "VERTEX" << std::endl;
        //std::cout << source.VertexSource << std::endl;
        //std::cout << "FRAGMENT" << std::endl;
        //std::cout << source.FragmentSource << std::endl;
        //float r = 0.0f;
        //float increment = 0.05f;

        float i = 40.0f;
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
			//shader.SetUniform4f("u_Color", r, 0.3f, 0.8f, 1.0f);`
            shader.SetUniform1f("u_Offset", t); //for each frame u send info from cpu to gpu

            renderer.Draw(va, ib, shader);

            // glDrawArrays(GL_TRIANGLES,0, 6); old trashy stuf
            if (t <= -380.0f) {        // left wall: offset needed to push left edge to 0
                i = 20.0f;
            }
            else if (t >= 380.0f) {  // right wall: offset to push right edge to 960
                i = -20.0f;
            }
            std::cout << t << std::endl;
            t += i;
            /* Swap front and back buffers */
            glfwSwapBuffers(window);

            /* Poll for and process events */
            glfwPollEvents();
        }

    }
    glfwTerminate();
    return 0;
}