//
// Created by parallels on 6/6/25.
//

#ifndef CAMERA_TEST_H
#define CAMERA_TEST_H

#include <stdint.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <float.h>

#include "../control/Camera.h"

typedef struct {
  sfRenderWindow* window;
  Camera* camera;
} CameraTestState;

static int setup_group_camera(void **state){
  printf("\nsetup_group_camera\n");

  CameraTestState* testState = malloc(sizeof(CameraTestState));
  if (!testState) return -1; // gestion d'erreur

  testState->window = create_Window("title", 2, 2);
  if (!testState->window) {
    free(testState);
    return -1;
  }

  testState->camera = new_camera_default(testState->window);
  if (!testState->camera) {
    destroy_Window(testState->window);
    free(testState);
    return -1;
  }

  *state = testState;
  return 0;
}

static void test_new_camera(void **state) {
  CameraTestState* testState = (CameraTestState*)(*state);

  Camera* pcam = new_camera(testState->window, 30);
  assert_int_equal(30, pcam->fps);
  free_camera(pcam);
}

static void test_update_camera(void **state) {
  CameraTestState* testState = (CameraTestState*)(*state);

  Point p1 = {1.0, 1.0};

  update_camera(testState->camera, p1);
  assert_float_equal(testState->camera->pview_center->x, p1.x, 0.001);
  assert_float_equal(testState->camera->pview_center->y, p1.y, 0.001);

  assert_float_equal(testState->camera->ref.x, 1.0, 0.001);
  assert_float_equal(testState->camera->ref.y, 1.0, 0.001);
}

static void test_all_renders(void **state) {
  CameraTestState* testState = (CameraTestState*)(*state);

  Map* pmap = init_map(10, 10, "../resources/others/backg.png");
  render_map_camera(testState->camera, pmap);
  free_map(pmap);

  Character* c1 = new_character_default();
  render_character_camera(testState->camera, c1);
  free_character(c1);
}

static int teardown_group_camera(void **state) {
  printf("\nteardown_group_camera\n");

  CameraTestState* testState = (CameraTestState*)(*state);

  free_camera(testState->camera);
  destroy_Window(testState->window);
  free(testState);

  return 0;
}


#endif //CAMERA_TEST_H
