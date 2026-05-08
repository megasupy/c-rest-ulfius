#include <ulfius.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT 8080

// callback for /helloworld
int callback_hello_world(const struct _u_request* request, struct _u_response * response, void * user_data) {
  ulfius_set_string_body_response(response, MHD_HTTP_OK, "Bruh!");
  return U_CALLBACK_CONTINUE;
}

int main(int argc, char** argv) {
  // Init instance
  struct _u_instance instance;
  if (ulfius_init_instance(&instance, PORT, NULL, NULL) != U_OK) {
    perror("Error ulfius_init_instance\n");
    exit(EXIT_FAILURE);
  }

  // Add the helloworld endpoint w/ the callback funciton
  ulfius_add_endpoint_by_val(&instance, "GET", "/helloworld", NULL, 0, &callback_hello_world, NULL);

  // Start the framework
  if (ulfius_start_framework(&instance) == U_OK) {
    printf("Start framework on port %d\n", instance.port);

    // wait for user to exit with <enter>
    getchar();
  } else {
    perror("Error starting framework\n");
  }
  printf("End Framework\n");

  ulfius_stop_framework(&instance);
  ulfius_clean_instance(&instance);
}