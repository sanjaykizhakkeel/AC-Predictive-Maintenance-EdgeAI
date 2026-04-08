


    // !!! This file is generated using emlearn !!!

    #include <stdint.h>


static inline int32_t hvac_rf_tree_0(const int16_t *features, int32_t features_length) {
          if (features[0] < 38) {
              if (features[11] < -4) {
                  return 3;
              } else {
                  if (features[9] < 0) {
                      if (features[2] < 0) {
                          return 0;
                      } else {
                          return 2;
                      }
                  } else {
                      if (features[0] < 26) {
                          return 2;
                      } else {
                          return 0;
                      }
                  }
              }
          } else {
              if (features[9] < 0) {
                  if (features[7] < 42) {
                      if (features[2] < 0) {
                          if (features[12] < 2) {
                              if (features[7] < 42) {
                                  if (features[9] < 0) {
                                      return 1;
                                  } else {
                                      if (features[0] < 42) {
                                          return 1;
                                      } else {
                                          if (features[6] < 1) {
                                              return 1;
                                          } else {
                                              return 4;
                                          }
                                      }
                                  }
                              } else {
                                  if (features[12] < 2) {
                                      return 1;
                                  } else {
                                      if (features[0] < 41) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  }
                              }
                          } else {
                              if (features[0] < 42) {
                                  if (features[5] < 3) {
                                      if (features[0] < 42) {
                                          if (features[2] < 0) {
                                              return 1;
                                          } else {
                                              if (features[0] < 41) {
                                                  return 1;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      return 1;
                                  }
                              } else {
                                  if (features[13] < 0) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              }
                          }
                      } else {
                          return 4;
                      }
                  } else {
                      if (features[0] < 42) {
                          if (features[6] < 1) {
                              return 1;
                          } else {
                              return 4;
                          }
                      } else {
                          if (features[13] < 0) {
                              return 1;
                          } else {
                              return 4;
                          }
                      }
                  }
              } else {
                  if (features[0] < 41) {
                      if (features[7] < 41) {
                          return 1;
                      } else {
                          if (features[5] < 3) {
                              if (features[12] < 3) {
                                  if (features[7] < 41) {
                                      return 4;
                                  } else {
                                      if (features[2] < 0) {
                                          return 1;
                                      } else {
                                          if (features[7] < 41) {
                                              return 1;
                                          } else {
                                              return 4;
                                          }
                                      }
                                  }
                              } else {
                                  if (features[11] < -4) {
                                      return 4;
                                  } else {
                                      return 4;
                                  }
                              }
                          } else {
                              return 4;
                          }
                      }
                  } else {
                      if (features[13] < 0) {
                          return 1;
                      } else {
                          return 4;
                      }
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_1(const int16_t *features, int32_t features_length) {
          if (features[11] < -2) {
              if (features[11] < -3) {
                  if (features[9] < 0) {
                      if (features[0] < 38) {
                          return 3;
                      } else {
                          if (features[3] < 1) {
                              if (features[13] < 0) {
                                  return 1;
                              } else {
                                  return 4;
                              }
                          } else {
                              if (features[4] < -1) {
                                  if (features[6] < 1) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  if (features[0] < 42) {
                                      if (features[13] < 0) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  } else {
                                      if (features[0] < 43) {
                                          if (features[7] < 42) {
                                              return 4;
                                          } else {
                                              return 4;
                                          }
                                      } else {
                                          return 4;
                                      }
                                  }
                              }
                          }
                      }
                  } else {
                      if (features[13] < 0) {
                          if (features[12] < 3) {
                              if (features[7] < 43) {
                                  return 1;
                              } else {
                                  return 3;
                              }
                          } else {
                              return 2;
                          }
                      } else {
                          return 4;
                      }
                  }
              } else {
                  if (features[0] < 33) {
                      return 2;
                  } else {
                      return 4;
                  }
              }
          } else {
              return 0;
          }
        }


static inline int32_t hvac_rf_tree_2(const int16_t *features, int32_t features_length) {
          if (features[5] < 2) {
              return 0;
          } else {
              if (features[9] < 0) {
                  if (features[12] < 2) {
                      if (features[2] < 0) {
                          if (features[7] < 43) {
                              if (features[10] < 1) {
                                  if (features[1] < 0) {
                                      if (features[0] < 43) {
                                          if (features[13] < 0) {
                                              if (features[8] < 0) {
                                                  return 1;
                                              } else {
                                                  return 1;
                                              }
                                          } else {
                                              return 4;
                                          }
                                      } else {
                                          return 4;
                                      }
                                  } else {
                                      if (features[13] < 0) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  }
                              } else {
                                  if (features[7] < 41) {
                                      if (features[1] < 0) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  } else {
                                      if (features[6] < 2) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  }
                              }
                          } else {
                              if (features[9] < 0) {
                                  if (features[0] < 40) {
                                      return 3;
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  if (features[9] < 0) {
                                      return 4;
                                  } else {
                                      return 3;
                                  }
                              }
                          }
                      } else {
                          if (features[4] < -1) {
                              if (features[7] < 44) {
                                  if (features[9] < 0) {
                                      if (features[0] < 43) {
                                          if (features[8] < 0) {
                                              if (features[11] < -4) {
                                                  return 1;
                                              } else {
                                                  return 1;
                                              }
                                          } else {
                                              return 4;
                                          }
                                      } else {
                                          if (features[6] < 1) {
                                              return 1;
                                          } else {
                                              return 4;
                                          }
                                      }
                                  } else {
                                      if (features[6] < 1) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  }
                              } else {
                                  if (features[2] < 0) {
                                      return 3;
                                  } else {
                                      return 4;
                                  }
                              }
                          } else {
                              if (features[2] < 0) {
                                  if (features[5] < 3) {
                                      if (features[4] < -1) {
                                          if (features[7] < 42) {
                                              if (features[11] < -4) {
                                                  return 1;
                                              } else {
                                                  return 1;
                                              }
                                          } else {
                                              if (features[4] < -1) {
                                                  return 3;
                                              } else {
                                                  return 4;
                                              }
                                          }
                                      } else {
                                          return 4;
                                      }
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  if (features[10] < 1) {
                                      if (features[6] < 1) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  } else {
                                      if (features[5] < 2) {
                                          if (features[7] < 42) {
                                              return 1;
                                          } else {
                                              return 4;
                                          }
                                      } else {
                                          if (features[9] < 0) {
                                              if (features[1] < 0) {
                                                  return 1;
                                              } else {
                                                  return 4;
                                              }
                                          } else {
                                              return 4;
                                          }
                                      }
                                  }
                              }
                          }
                      }
                  } else {
                      if (features[6] < 1) {
                          if (features[1] < 0) {
                              if (features[5] < 3) {
                                  if (features[6] < 0) {
                                      if (features[9] < 0) {
                                          if (features[6] < 0) {
                                              return 1;
                                          } else {
                                              return 3;
                                          }
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      if (features[5] < 2) {
                                          if (features[3] < 0) {
                                              return 3;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          if (features[7] < 44) {
                                              return 1;
                                          } else {
                                              return 3;
                                          }
                                      }
                                  }
                              } else {
                                  return 2;
                              }
                          } else {
                              return 2;
                          }
                      } else {
                          if (features[7] < 40) {
                              return 2;
                          } else {
                              return 4;
                          }
                      }
                  }
              } else {
                  if (features[13] < 0) {
                      if (features[0] < 26) {
                          return 2;
                      } else {
                          return 1;
                      }
                  } else {
                      return 4;
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_3(const int16_t *features, int32_t features_length) {
          if (features[0] < 27) {
              return 2;
          } else {
              if (features[6] < 1) {
                  if (features[11] < -3) {
                      if (features[12] < 2) {
                          if (features[0] < 38) {
                              return 3;
                          } else {
                              return 1;
                          }
                      } else {
                          if (features[7] < 43) {
                              return 1;
                          } else {
                              return 3;
                          }
                      }
                  } else {
                      return 0;
                  }
              } else {
                  return 4;
              }
          }
        }


static inline int32_t hvac_rf_tree_4(const int16_t *features, int32_t features_length) {
          if (features[1] < 0) {
              if (features[12] < 2) {
                  return 0;
              } else {
                  if (features[8] < 0) {
                      if (features[3] < 1) {
                          if (features[2] < 0) {
                              if (features[7] < 43) {
                                  if (features[5] < 3) {
                                      if (features[4] < -1) {
                                          if (features[4] < -1) {
                                              return 1;
                                          } else {
                                              if (features[13] < -1) {
                                                  return 1;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      } else {
                                          if (features[8] < 0) {
                                              return 1;
                                          } else {
                                              return 4;
                                          }
                                      }
                                  } else {
                                      if (features[13] < 0) {
                                          return 4;
                                      } else {
                                          return 4;
                                      }
                                  }
                              } else {
                                  if (features[6] < 2) {
                                      return 3;
                                  } else {
                                      return 4;
                                  }
                              }
                          } else {
                              if (features[7] < 42) {
                                  if (features[6] < 2) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  if (features[13] < 0) {
                                      if (features[0] < 39) {
                                          return 3;
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      return 4;
                                  }
                              }
                          }
                      } else {
                          if (features[13] < 0) {
                              if (features[0] < 38) {
                                  if (features[13] < -1) {
                                      return 3;
                                  } else {
                                      return 2;
                                  }
                              } else {
                                  return 1;
                              }
                          } else {
                              return 4;
                          }
                      }
                  } else {
                      if (features[6] < 1) {
                          if (features[12] < 3) {
                              if (features[9] < 0) {
                                  if (features[0] < 38) {
                                      return 3;
                                  } else {
                                      return 1;
                                  }
                              } else {
                                  if (features[0] < 37) {
                                      return 3;
                                  } else {
                                      return 1;
                                  }
                              }
                          } else {
                              return 2;
                          }
                      } else {
                          return 4;
                      }
                  }
              }
          } else {
              if (features[12] < 3) {
                  if (features[13] < 0) {
                      return 2;
                  } else {
                      return 4;
                  }
              } else {
                  if (features[7] < 26) {
                      return 2;
                  } else {
                      return 2;
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_5(const int16_t *features, int32_t features_length) {
          if (features[7] < 26) {
              return 2;
          } else {
              if (features[7] < 34) {
                  return 0;
              } else {
                  if (features[13] < 0) {
                      if (features[3] < 1) {
                          if (features[8] < 0) {
                              if (features[1] < 0) {
                                  if (features[5] < 2) {
                                      if (features[4] < -1) {
                                          if (features[6] < 1) {
                                              if (features[9] < 0) {
                                                  return 3;
                                              } else {
                                                  return 3;
                                              }
                                          } else {
                                              if (features[0] < 38) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      } else {
                                          if (features[0] < 38) {
                                              return 3;
                                          } else {
                                              return 1;
                                          }
                                      }
                                  } else {
                                      if (features[4] < -2) {
                                          if (features[8] < 0) {
                                              return 1;
                                          } else {
                                              if (features[12] < 2) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      } else {
                                          if (features[6] < 0) {
                                              return 1;
                                          } else {
                                              return 1;
                                          }
                                      }
                                  }
                              } else {
                                  if (features[2] < 0) {
                                      if (features[9] < 0) {
                                          if (features[5] < 2) {
                                              return 1;
                                          } else {
                                              if (features[4] < -1) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      if (features[13] < -1) {
                                          if (features[1] < 0) {
                                              return 3;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          return 1;
                                      }
                                  }
                              }
                          } else {
                              if (features[4] < -2) {
                                  if (features[3] < 1) {
                                      if (features[8] < 0) {
                                          return 3;
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      return 1;
                                  }
                              } else {
                                  if (features[9] < 0) {
                                      if (features[5] < 2) {
                                          if (features[2] < 0) {
                                              if (features[7] < 43) {
                                                  return 1;
                                              } else {
                                                  return 3;
                                              }
                                          } else {
                                              if (features[7] < 41) {
                                                  return 1;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      } else {
                                          if (features[0] < 38) {
                                              return 3;
                                          } else {
                                              return 1;
                                          }
                                      }
                                  } else {
                                      if (features[1] < 0) {
                                          if (features[3] < 0) {
                                              return 1;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          return 1;
                                      }
                                  }
                              }
                          }
                      } else {
                          if (features[3] < 1) {
                              if (features[1] < 0) {
                                  if (features[10] < 1) {
                                      if (features[0] < 38) {
                                          return 3;
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      if (features[7] < 43) {
                                          return 1;
                                      } else {
                                          return 3;
                                      }
                                  }
                              } else {
                                  if (features[11] < -4) {
                                      if (features[3] < 1) {
                                          if (features[0] < 40) {
                                              return 3;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      if (features[12] < 2) {
                                          return 3;
                                      } else {
                                          return 1;
                                      }
                                  }
                              }
                          } else {
                              if (features[7] < 44) {
                                  return 1;
                              } else {
                                  return 3;
                              }
                          }
                      }
                  } else {
                      return 4;
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_6(const int16_t *features, int32_t features_length) {
          if (features[12] < 2) {
              return 0;
          } else {
              if (features[0] < 30) {
                  return 2;
              } else {
                  if (features[9] < 0) {
                      if (features[2] < 0) {
                          if (features[3] < 1) {
                              if (features[1] < 0) {
                                  if (features[7] < 43) {
                                      if (features[13] < 0) {
                                          if (features[7] < 42) {
                                              return 1;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          return 4;
                                      }
                                  } else {
                                      if (features[0] < 40) {
                                          return 3;
                                      } else {
                                          return 4;
                                      }
                                  }
                              } else {
                                  if (features[6] < 1) {
                                      if (features[0] < 38) {
                                          return 3;
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      return 4;
                                  }
                              }
                          } else {
                              if (features[7] < 42) {
                                  if (features[13] < 0) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  if (features[13] < 0) {
                                      if (features[0] < 39) {
                                          return 3;
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      return 4;
                                  }
                              }
                          }
                      } else {
                          if (features[7] < 42) {
                              if (features[5] < 3) {
                                  if (features[13] < 0) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  return 4;
                              }
                          } else {
                              if (features[0] < 39) {
                                  return 3;
                              } else {
                                  if (features[12] < 2) {
                                      if (features[4] < -1) {
                                          if (features[0] < 43) {
                                              return 1;
                                          } else {
                                              return 4;
                                          }
                                      } else {
                                          if (features[13] < 0) {
                                              return 4;
                                          } else {
                                              return 4;
                                          }
                                      }
                                  } else {
                                      if (features[4] < -2) {
                                          return 1;
                                      } else {
                                          if (features[1] < 0) {
                                              if (features[12] < 3) {
                                                  return 4;
                                              } else {
                                                  return 1;
                                              }
                                          } else {
                                              return 4;
                                          }
                                      }
                                  }
                              }
                          }
                      }
                  } else {
                      if (features[0] < 42) {
                          if (features[1] < 0) {
                              if (features[7] < 42) {
                                  if (features[4] < -1) {
                                      if (features[6] < 1) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  } else {
                                      if (features[0] < 41) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  }
                              } else {
                                  if (features[6] < 1) {
                                      if (features[0] < 39) {
                                          return 3;
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      return 4;
                                  }
                              }
                          } else {
                              if (features[5] < 2) {
                                  if (features[13] < 0) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  return 4;
                              }
                          }
                      } else {
                          if (features[13] < 0) {
                              return 1;
                          } else {
                              return 4;
                          }
                      }
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_7(const int16_t *features, int32_t features_length) {
          if (features[0] < 27) {
              return 2;
          } else {
              if (features[6] < 1) {
                  if (features[7] < 43) {
                      if (features[4] < -1) {
                          if (features[7] < 42) {
                              return 1;
                          } else {
                              if (features[4] < -1) {
                                  return 1;
                              } else {
                                  return 1;
                              }
                          }
                      } else {
                          return 0;
                      }
                  } else {
                      return 3;
                  }
              } else {
                  return 4;
              }
          }
        }


static inline int32_t hvac_rf_tree_8(const int16_t *features, int32_t features_length) {
          if (features[0] < 38) {
              if (features[0] < 33) {
                  if (features[12] < 2) {
                      return 0;
                  } else {
                      return 2;
                  }
              } else {
                  return 3;
              }
          } else {
              if (features[7] < 42) {
                  if (features[1] < 0) {
                      if (features[13] < 0) {
                          return 1;
                      } else {
                          return 4;
                      }
                  } else {
                      if (features[6] < 1) {
                          return 1;
                      } else {
                          return 4;
                      }
                  }
              } else {
                  if (features[13] < 0) {
                      return 1;
                  } else {
                      return 4;
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_9(const int16_t *features, int32_t features_length) {
          if (features[4] < -1) {
              if (features[0] < 38) {
                  if (features[9] < 0) {
                      return 3;
                  } else {
                      return 2;
                  }
              } else {
                  if (features[11] < -4) {
                      if (features[8] < 0) {
                          if (features[1] < 0) {
                              if (features[0] < 43) {
                                  if (features[3] < 1) {
                                      if (features[6] < 2) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  } else {
                                      if (features[5] < 2) {
                                          if (features[0] < 40) {
                                              return 1;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          return 4;
                                      }
                                  }
                              } else {
                                  if (features[7] < 41) {
                                      if (features[13] < 0) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  } else {
                                      if (features[11] < -4) {
                                          return 4;
                                      } else {
                                          if (features[4] < -1) {
                                              return 1;
                                          } else {
                                              return 4;
                                          }
                                      }
                                  }
                              }
                          } else {
                              if (features[6] < 1) {
                                  return 1;
                              } else {
                                  return 4;
                              }
                          }
                      } else {
                          if (features[6] < 1) {
                              return 1;
                          } else {
                              return 4;
                          }
                      }
                  } else {
                      if (features[7] < 41) {
                          if (features[0] < 43) {
                              if (features[6] < 1) {
                                  return 1;
                              } else {
                                  return 4;
                              }
                          } else {
                              if (features[6] < 2) {
                                  return 4;
                              } else {
                                  return 4;
                              }
                          }
                      } else {
                          if (features[6] < 1) {
                              return 1;
                          } else {
                              return 4;
                          }
                      }
                  }
              }
          } else {
              if (features[2] < 0) {
                  return 0;
              } else {
                  if (features[7] < 34) {
                      return 2;
                  } else {
                      return 4;
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_10(const int16_t *features, int32_t features_length) {
          if (features[8] < 0) {
              if (features[11] < -3) {
                  if (features[6] < 1) {
                      if (features[1] < 0) {
                          if (features[7] < 43) {
                              if (features[5] < 2) {
                                  if (features[7] < 42) {
                                      return 1;
                                  } else {
                                      return 3;
                                  }
                              } else {
                                  if (features[0] < 39) {
                                      return 1;
                                  } else {
                                      return 1;
                                  }
                              }
                          } else {
                              return 3;
                          }
                      } else {
                          if (features[0] < 38) {
                              if (features[4] < -1) {
                                  return 3;
                              } else {
                                  return 2;
                              }
                          } else {
                              return 1;
                          }
                      }
                  } else {
                      return 4;
                  }
              } else {
                  return 0;
              }
          } else {
              if (features[13] < 0) {
                  return 2;
              } else {
                  return 4;
              }
          }
        }


static inline int32_t hvac_rf_tree_11(const int16_t *features, int32_t features_length) {
          if (features[6] < 0) {
              if (features[0] < 33) {
                  return 0;
              } else {
                  return 1;
              }
          } else {
              if (features[7] < 27) {
                  return 2;
              } else {
                  if (features[13] < 0) {
                      if (features[5] < 2) {
                          if (features[1] < 0) {
                              if (features[3] < 1) {
                                  if (features[0] < 38) {
                                      return 3;
                                  } else {
                                      return 1;
                                  }
                              } else {
                                  if (features[13] < 0) {
                                      if (features[12] < 2) {
                                          if (features[2] < 0) {
                                              if (features[7] < 45) {
                                                  return 1;
                                              } else {
                                                  return 3;
                                              }
                                          } else {
                                              if (features[0] < 38) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      } else {
                                          if (features[7] < 43) {
                                              return 1;
                                          } else {
                                              return 3;
                                          }
                                      }
                                  } else {
                                      return 0;
                                  }
                              }
                          } else {
                              if (features[7] < 44) {
                                  return 1;
                              } else {
                                  return 3;
                              }
                          }
                      } else {
                          if (features[0] < 38) {
                              return 3;
                          } else {
                              return 1;
                          }
                      }
                  } else {
                      return 4;
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_12(const int16_t *features, int32_t features_length) {
          if (features[0] < 26) {
              return 2;
          } else {
              if (features[12] < 2) {
                  return 0;
              } else {
                  if (features[6] < 1) {
                      if (features[2] < 0) {
                          if (features[8] < 0) {
                              if (features[7] < 43) {
                                  return 1;
                              } else {
                                  return 3;
                              }
                          } else {
                              if (features[5] < 2) {
                                  if (features[10] < 1) {
                                      if (features[6] < 1) {
                                          if (features[7] < 43) {
                                              return 1;
                                          } else {
                                              return 3;
                                          }
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      if (features[7] < 44) {
                                          return 1;
                                      } else {
                                          return 3;
                                      }
                                  }
                              } else {
                                  if (features[12] < 2) {
                                      if (features[7] < 43) {
                                          return 1;
                                      } else {
                                          return 3;
                                      }
                                  } else {
                                      if (features[6] < 0) {
                                          if (features[10] < 1) {
                                              return 3;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          if (features[13] < -1) {
                                              if (features[3] < 1) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          } else {
                                              if (features[1] < 0) {
                                                  return 1;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      }
                                  }
                              }
                          }
                      } else {
                          if (features[7] < 43) {
                              return 1;
                          } else {
                              return 3;
                          }
                      }
                  } else {
                      return 4;
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_13(const int16_t *features, int32_t features_length) {
          if (features[11] < -2) {
              if (features[0] < 38) {
                  if (features[0] < 30) {
                      return 2;
                  } else {
                      return 3;
                  }
              } else {
                  if (features[7] < 41) {
                      if (features[8] < 0) {
                          if (features[1] < 0) {
                              if (features[9] < 0) {
                                  if (features[6] < 1) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  if (features[2] < 0) {
                                      if (features[11] < -4) {
                                          if (features[12] < 2) {
                                              return 1;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          if (features[2] < 0) {
                                              return 4;
                                          } else {
                                              return 4;
                                          }
                                      }
                                  } else {
                                      return 4;
                                  }
                              }
                          } else {
                              if (features[6] < 1) {
                                  return 1;
                              } else {
                                  return 4;
                              }
                          }
                      } else {
                          if (features[11] < -4) {
                              if (features[3] < 1) {
                                  return 1;
                              } else {
                                  return 1;
                              }
                          } else {
                              if (features[0] < 41) {
                                  return 1;
                              } else {
                                  return 4;
                              }
                          }
                      }
                  } else {
                      if (features[13] < 0) {
                          return 1;
                      } else {
                          return 4;
                      }
                  }
              }
          } else {
              return 0;
          }
        }


static inline int32_t hvac_rf_tree_14(const int16_t *features, int32_t features_length) {
          if (features[1] < 0) {
              if (features[5] < 2) {
                  return 0;
              } else {
                  if (features[13] < 0) {
                      if (features[6] < 0) {
                          if (features[0] < 38) {
                              return 3;
                          } else {
                              return 1;
                          }
                      } else {
                          if (features[7] < 43) {
                              if (features[11] < -4) {
                                  return 1;
                              } else {
                                  return 2;
                              }
                          } else {
                              return 3;
                          }
                      }
                  } else {
                      return 4;
                  }
              }
          } else {
              if (features[4] < -1) {
                  if (features[9] < 0) {
                      return 4;
                  } else {
                      return 2;
                  }
              } else {
                  if (features[6] < 2) {
                      return 2;
                  } else {
                      return 4;
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_15(const int16_t *features, int32_t features_length) {
          if (features[0] < 38) {
              if (features[6] < 1) {
                  if (features[11] < -3) {
                      return 3;
                  } else {
                      if (features[2] < 0) {
                          return 0;
                      } else {
                          return 2;
                      }
                  }
              } else {
                  if (features[5] < 2) {
                      return 3;
                  } else {
                      return 2;
                  }
              }
          } else {
              if (features[0] < 42) {
                  if (features[7] < 41) {
                      if (features[13] < 0) {
                          return 1;
                      } else {
                          return 4;
                      }
                  } else {
                      if (features[10] < 1) {
                          if (features[12] < 2) {
                              return 1;
                          } else {
                              if (features[9] < 0) {
                                  if (features[8] < 0) {
                                      if (features[13] < -1) {
                                          return 1;
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  if (features[1] < 0) {
                                      return 1;
                                  } else {
                                      if (features[12] < 3) {
                                          return 4;
                                      } else {
                                          return 4;
                                      }
                                  }
                              }
                          }
                      } else {
                          if (features[6] < 1) {
                              return 1;
                          } else {
                              return 4;
                          }
                      }
                  }
              } else {
                  if (features[12] < 2) {
                      if (features[10] < 1) {
                          if (features[13] < 0) {
                              return 1;
                          } else {
                              return 4;
                          }
                      } else {
                          return 4;
                      }
                  } else {
                      if (features[0] < 43) {
                          if (features[13] < 0) {
                              return 1;
                          } else {
                              return 4;
                          }
                      } else {
                          if (features[13] < 0) {
                              return 1;
                          } else {
                              return 4;
                          }
                      }
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_16(const int16_t *features, int32_t features_length) {
          if (features[13] < 0) {
              if (features[0] < 38) {
                  if (features[12] < 3) {
                      if (features[0] < 33) {
                          return 0;
                      } else {
                          return 3;
                      }
                  } else {
                      return 2;
                  }
              } else {
                  if (features[13] < 0) {
                      return 1;
                  } else {
                      return 1;
                  }
              }
          } else {
              return 4;
          }
        }


static inline int32_t hvac_rf_tree_17(const int16_t *features, int32_t features_length) {
          if (features[12] < 2) {
              return 0;
          } else {
              if (features[4] < -1) {
                  if (features[9] < 0) {
                      if (features[6] < 1) {
                          if (features[3] < 1) {
                              if (features[7] < 42) {
                                  return 1;
                              } else {
                                  if (features[2] < 0) {
                                      return 3;
                                  } else {
                                      return 1;
                                  }
                              }
                          } else {
                              if (features[5] < 2) {
                                  if (features[11] < -4) {
                                      if (features[10] < 1) {
                                          if (features[7] < 45) {
                                              return 1;
                                          } else {
                                              return 3;
                                          }
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      if (features[10] < 1) {
                                          if (features[0] < 38) {
                                              return 3;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          if (features[10] < 1) {
                                              if (features[10] < 1) {
                                                  return 1;
                                              } else {
                                                  return 1;
                                              }
                                          } else {
                                              return 1;
                                          }
                                      }
                                  }
                              } else {
                                  if (features[0] < 38) {
                                      return 3;
                                  } else {
                                      return 1;
                                  }
                              }
                          }
                      } else {
                          return 4;
                      }
                  } else {
                      if (features[4] < -1) {
                          if (features[13] < 0) {
                              if (features[0] < 38) {
                                  return 3;
                              } else {
                                  return 1;
                              }
                          } else {
                              return 4;
                          }
                      } else {
                          if (features[6] < 1) {
                              if (features[13] < -1) {
                                  if (features[13] < -1) {
                                      return 1;
                                  } else {
                                      return 1;
                                  }
                              } else {
                                  return 2;
                              }
                          } else {
                              return 4;
                          }
                      }
                  }
              } else {
                  if (features[6] < 2) {
                      return 2;
                  } else {
                      return 4;
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_18(const int16_t *features, int32_t features_length) {
          if (features[0] < 27) {
              return 2;
          } else {
              if (features[13] < 0) {
                  if (features[11] < -3) {
                      if (features[2] < 0) {
                          if (features[11] < -4) {
                              if (features[1] < 0) {
                                  if (features[9] < 0) {
                                      if (features[5] < 2) {
                                          if (features[7] < 42) {
                                              return 1;
                                          } else {
                                              return 3;
                                          }
                                      } else {
                                          if (features[9] < 0) {
                                              return 1;
                                          } else {
                                              return 1;
                                          }
                                      }
                                  } else {
                                      if (features[7] < 43) {
                                          return 1;
                                      } else {
                                          return 3;
                                      }
                                  }
                              } else {
                                  if (features[5] < 2) {
                                      if (features[0] < 38) {
                                          return 3;
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      if (features[13] < -1) {
                                          if (features[2] < 0) {
                                              if (features[7] < 44) {
                                                  return 1;
                                              } else {
                                                  return 3;
                                              }
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          return 1;
                                      }
                                  }
                              }
                          } else {
                              if (features[8] < 0) {
                                  if (features[1] < 0) {
                                      if (features[5] < 2) {
                                          if (features[4] < -1) {
                                              return 3;
                                          } else {
                                              return 3;
                                          }
                                      } else {
                                          return 3;
                                      }
                                  } else {
                                      if (features[0] < 38) {
                                          return 3;
                                      } else {
                                          if (features[9] < 0) {
                                              return 1;
                                          } else {
                                              return 1;
                                          }
                                      }
                                  }
                              } else {
                                  if (features[5] < 2) {
                                      return 3;
                                  } else {
                                      if (features[2] < 0) {
                                          return 3;
                                      } else {
                                          if (features[4] < -2) {
                                              if (features[4] < -2) {
                                                  return 1;
                                              } else {
                                                  return 3;
                                              }
                                          } else {
                                              if (features[2] < 0) {
                                                  return 1;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      }
                                  }
                              }
                          }
                      } else {
                          if (features[3] < 1) {
                              if (features[10] < 1) {
                                  if (features[6] < 1) {
                                      if (features[7] < 43) {
                                          return 1;
                                      } else {
                                          return 3;
                                      }
                                  } else {
                                      if (features[1] < 0) {
                                          if (features[0] < 38) {
                                              return 3;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          return 1;
                                      }
                                  }
                              } else {
                                  if (features[7] < 44) {
                                      return 1;
                                  } else {
                                      return 3;
                                  }
                              }
                          } else {
                              if (features[7] < 44) {
                                  if (features[8] < 0) {
                                      return 1;
                                  } else {
                                      if (features[3] < 1) {
                                          return 1;
                                      } else {
                                          return 1;
                                      }
                                  }
                              } else {
                                  return 3;
                              }
                          }
                      }
                  } else {
                      return 0;
                  }
              } else {
                  if (features[11] < -3) {
                      return 4;
                  } else {
                      return 0;
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_19(const int16_t *features, int32_t features_length) {
          if (features[11] < -2) {
              if (features[11] < -3) {
                  if (features[13] < 0) {
                      if (features[0] < 38) {
                          if (features[2] < 0) {
                              return 3;
                          } else {
                              return 2;
                          }
                      } else {
                          return 1;
                      }
                  } else {
                      return 4;
                  }
              } else {
                  if (features[8] < 0) {
                      if (features[12] < 3) {
                          return 4;
                      } else {
                          return 2;
                      }
                  } else {
                      return 2;
                  }
              }
          } else {
              return 0;
          }
        }


static inline int32_t hvac_rf_tree_20(const int16_t *features, int32_t features_length) {
          if (features[5] < 2) {
              return 0;
          } else {
              if (features[13] < 0) {
                  if (features[1] < 0) {
                      if (features[6] < 1) {
                          if (features[3] < 1) {
                              if (features[7] < 42) {
                                  return 1;
                              } else {
                                  return 3;
                              }
                          } else {
                              if (features[0] < 38) {
                                  return 3;
                              } else {
                                  return 1;
                              }
                          }
                      } else {
                          if (features[4] < -1) {
                              if (features[7] < 43) {
                                  return 1;
                              } else {
                                  return 3;
                              }
                          } else {
                              return 2;
                          }
                      }
                  } else {
                      if (features[12] < 3) {
                          if (features[12] < 2) {
                              return 1;
                          } else {
                              return 4;
                          }
                      } else {
                          return 2;
                      }
                  }
              } else {
                  return 4;
              }
          }
        }


static inline int32_t hvac_rf_tree_21(const int16_t *features, int32_t features_length) {
          if (features[7] < 34) {
              if (features[7] < 26) {
                  return 2;
              } else {
                  if (features[2] < 0) {
                      return 0;
                  } else {
                      return 2;
                  }
              }
          } else {
              if (features[1] < 0) {
                  if (features[6] < 1) {
                      if (features[8] < 0) {
                          if (features[0] < 38) {
                              return 3;
                          } else {
                              return 1;
                          }
                      } else {
                          if (features[0] < 38) {
                              return 3;
                          } else {
                              return 1;
                          }
                      }
                  } else {
                      return 4;
                  }
              } else {
                  if (features[7] < 41) {
                      if (features[6] < 2) {
                          return 1;
                      } else {
                          return 4;
                      }
                  } else {
                      if (features[9] < 0) {
                          if (features[13] < 0) {
                              if (features[7] < 42) {
                                  return 1;
                              } else {
                                  return 1;
                              }
                          } else {
                              return 4;
                          }
                      } else {
                          if (features[13] < 0) {
                              return 1;
                          } else {
                              return 4;
                          }
                      }
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_22(const int16_t *features, int32_t features_length) {
          if (features[6] < 1) {
              if (features[6] < 0) {
                  if (features[1] < 0) {
                      if (features[4] < -1) {
                          if (features[11] < -4) {
                              return 3;
                          } else {
                              return 1;
                          }
                      } else {
                          return 0;
                      }
                  } else {
                      return 1;
                  }
              } else {
                  if (features[11] < -4) {
                      if (features[4] < -1) {
                          if (features[0] < 38) {
                              return 3;
                          } else {
                              return 1;
                          }
                      } else {
                          if (features[6] < 1) {
                              if (features[13] < -1) {
                                  if (features[7] < 44) {
                                      return 1;
                                  } else {
                                      return 3;
                                  }
                              } else {
                                  if (features[5] < 2) {
                                      if (features[4] < -1) {
                                          if (features[1] < 0) {
                                              return 3;
                                          } else {
                                              return 3;
                                          }
                                      } else {
                                          if (features[13] < -1) {
                                              return 1;
                                          } else {
                                              return 1;
                                          }
                                      }
                                  } else {
                                      if (features[3] < 1) {
                                          if (features[7] < 44) {
                                              return 1;
                                          } else {
                                              return 3;
                                          }
                                      } else {
                                          if (features[0] < 39) {
                                              return 1;
                                          } else {
                                              return 1;
                                          }
                                      }
                                  }
                              }
                          } else {
                              if (features[10] < 1) {
                                  if (features[13] < 0) {
                                      if (features[7] < 44) {
                                          return 1;
                                      } else {
                                          return 3;
                                      }
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  return 2;
                              }
                          }
                      }
                  } else {
                      if (features[9] < 0) {
                          return 0;
                      } else {
                          return 2;
                      }
                  }
              }
          } else {
              return 4;
          }
        }


static inline int32_t hvac_rf_tree_23(const int16_t *features, int32_t features_length) {
          if (features[5] < 3) {
              if (features[6] < 1) {
                  if (features[7] < 34) {
                      if (features[11] < -3) {
                          return 2;
                      } else {
                          return 0;
                      }
                  } else {
                      if (features[7] < 43) {
                          if (features[7] < 43) {
                              return 1;
                          } else {
                              return 1;
                          }
                      } else {
                          return 3;
                      }
                  }
              } else {
                  return 4;
              }
          } else {
              if (features[13] < 0) {
                  return 2;
              } else {
                  return 4;
              }
          }
        }


static inline int32_t hvac_rf_tree_24(const int16_t *features, int32_t features_length) {
          if (features[6] < 1) {
              if (features[7] < 43) {
                  if (features[7] < 26) {
                      return 2;
                  } else {
                      if (features[0] < 33) {
                          return 0;
                      } else {
                          if (features[0] < 37) {
                              return 3;
                          } else {
                              if (features[13] < -1) {
                                  return 1;
                              } else {
                                  return 1;
                              }
                          }
                      }
                  }
              } else {
                  return 3;
              }
          } else {
              return 4;
          }
        }


static inline int32_t hvac_rf_tree_25(const int16_t *features, int32_t features_length) {
          if (features[0] < 38) {
              if (features[13] < -1) {
                  if (features[11] < -3) {
                      return 3;
                  } else {
                      if (features[11] < -3) {
                          return 2;
                      } else {
                          return 0;
                      }
                  }
              } else {
                  if (features[5] < 2) {
                      return 0;
                  } else {
                      if (features[4] < -1) {
                          return 2;
                      } else {
                          return 2;
                      }
                  }
              }
          } else {
              if (features[7] < 42) {
                  if (features[11] < -4) {
                      if (features[1] < 0) {
                          if (features[8] < 0) {
                              if (features[13] < 0) {
                                  return 1;
                              } else {
                                  return 4;
                              }
                          } else {
                              if (features[6] < 2) {
                                  return 1;
                              } else {
                                  return 4;
                              }
                          }
                      } else {
                          if (features[13] < 0) {
                              return 1;
                          } else {
                              return 4;
                          }
                      }
                  } else {
                      if (features[13] < 0) {
                          return 1;
                      } else {
                          return 4;
                      }
                  }
              } else {
                  if (features[3] < 0) {
                      if (features[6] < 1) {
                          return 1;
                      } else {
                          return 4;
                      }
                  } else {
                      if (features[6] < 1) {
                          return 1;
                      } else {
                          return 4;
                      }
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_26(const int16_t *features, int32_t features_length) {
          if (features[6] < 1) {
              if (features[6] < 0) {
                  if (features[7] < 35) {
                      return 0;
                  } else {
                      if (features[0] < 40) {
                          return 3;
                      } else {
                          return 1;
                      }
                  }
              } else {
                  if (features[12] < 3) {
                      if (features[3] < 1) {
                          if (features[2] < 0) {
                              if (features[8] < 0) {
                                  if (features[7] < 42) {
                                      return 1;
                                  } else {
                                      return 3;
                                  }
                              } else {
                                  if (features[7] < 43) {
                                      return 1;
                                  } else {
                                      return 3;
                                  }
                              }
                          } else {
                              if (features[8] < 0) {
                                  if (features[1] < 0) {
                                      if (features[7] < 43) {
                                          return 1;
                                      } else {
                                          return 3;
                                      }
                                  } else {
                                      if (features[13] < -1) {
                                          return 1;
                                      } else {
                                          return 1;
                                      }
                                  }
                              } else {
                                  if (features[2] < 0) {
                                      if (features[7] < 43) {
                                          return 1;
                                      } else {
                                          return 3;
                                      }
                                  } else {
                                      return 2;
                                  }
                              }
                          }
                      } else {
                          if (features[0] < 38) {
                              if (features[11] < -3) {
                                  return 3;
                              } else {
                                  if (features[1] < 0) {
                                      return 0;
                                  } else {
                                      return 2;
                                  }
                              }
                          } else {
                              if (features[12] < 3) {
                                  if (features[13] < -1) {
                                      return 1;
                                  } else {
                                      return 1;
                                  }
                              } else {
                                  return 1;
                              }
                          }
                      }
                  } else {
                      return 2;
                  }
              }
          } else {
              return 4;
          }
        }


static inline int32_t hvac_rf_tree_27(const int16_t *features, int32_t features_length) {
          if (features[0] < 27) {
              return 2;
          } else {
              if (features[0] < 33) {
                  return 0;
              } else {
                  if (features[7] < 44) {
                      if (features[12] < 2) {
                          if (features[13] < 0) {
                              if (features[8] < 0) {
                                  if (features[0] < 38) {
                                      return 3;
                                  } else {
                                      return 1;
                                  }
                              } else {
                                  if (features[3] < 0) {
                                      if (features[7] < 43) {
                                          return 1;
                                      } else {
                                          return 3;
                                      }
                                  } else {
                                      return 1;
                                  }
                              }
                          } else {
                              return 4;
                          }
                      } else {
                          if (features[7] < 41) {
                              if (features[0] < 43) {
                                  if (features[13] < 0) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  if (features[12] < 3) {
                                      if (features[3] < 1) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  } else {
                                      return 4;
                                  }
                              }
                          } else {
                              if (features[2] < 0) {
                                  if (features[6] < 1) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  if (features[13] < 0) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              }
                          }
                      }
                  } else {
                      if (features[0] < 39) {
                          return 3;
                      } else {
                          return 4;
                      }
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_28(const int16_t *features, int32_t features_length) {
          if (features[11] < -2) {
              if (features[0] < 38) {
                  if (features[11] < -4) {
                      return 3;
                  } else {
                      return 2;
                  }
              } else {
                  if (features[0] < 42) {
                      if (features[13] < 0) {
                          return 1;
                      } else {
                          return 4;
                      }
                  } else {
                      if (features[7] < 41) {
                          if (features[0] < 43) {
                              if (features[9] < 0) {
                                  if (features[13] < 0) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  return 4;
                              }
                          } else {
                              if (features[12] < 3) {
                                  if (features[6] < 2) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  return 4;
                              }
                          }
                      } else {
                          if (features[10] < 0) {
                              if (features[0] < 43) {
                                  if (features[6] < 1) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  return 4;
                              }
                          } else {
                              if (features[13] < 0) {
                                  return 1;
                              } else {
                                  return 4;
                              }
                          }
                      }
                  }
              }
          } else {
              return 0;
          }
        }


static inline int32_t hvac_rf_tree_29(const int16_t *features, int32_t features_length) {
          if (features[0] < 27) {
              return 2;
          } else {
              if (features[7] < 34) {
                  return 0;
              } else {
                  if (features[1] < 0) {
                      if (features[0] < 38) {
                          return 3;
                      } else {
                          if (features[9] < 0) {
                              if (features[13] < 0) {
                                  return 1;
                              } else {
                                  return 4;
                              }
                          } else {
                              if (features[8] < 0) {
                                  if (features[0] < 42) {
                                      if (features[13] < 0) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  if (features[1] < 0) {
                                      return 4;
                                  } else {
                                      return 4;
                                  }
                              }
                          }
                      }
                  } else {
                      if (features[1] < 0) {
                          if (features[13] < 0) {
                              if (features[2] < 0) {
                                  if (features[8] < 0) {
                                      if (features[7] < 43) {
                                          return 1;
                                      } else {
                                          return 3;
                                      }
                                  } else {
                                      if (features[8] < 0) {
                                          if (features[4] < -1) {
                                              return 1;
                                          } else {
                                              return 3;
                                          }
                                      } else {
                                          return 1;
                                      }
                                  }
                              } else {
                                  if (features[10] < 0) {
                                      if (features[0] < 39) {
                                          return 3;
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      if (features[0] < 37) {
                                          return 3;
                                      } else {
                                          return 1;
                                      }
                                  }
                              }
                          } else {
                              return 4;
                          }
                      } else {
                          if (features[6] < 1) {
                              if (features[13] < -1) {
                                  return 3;
                              } else {
                                  return 1;
                              }
                          } else {
                              return 4;
                          }
                      }
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_30(const int16_t *features, int32_t features_length) {
          if (features[12] < 2) {
              return 0;
          } else {
              if (features[5] < 3) {
                  if (features[7] < 44) {
                      if (features[6] < 1) {
                          if (features[7] < 31) {
                              return 2;
                          } else {
                              if (features[0] < 38) {
                                  return 3;
                              } else {
                                  return 1;
                              }
                          }
                      } else {
                          return 4;
                      }
                  } else {
                      if (features[10] < 1) {
                          if (features[0] < 39) {
                              return 3;
                          } else {
                              return 4;
                          }
                      } else {
                          return 4;
                      }
                  }
              } else {
                  if (features[6] < 2) {
                      return 2;
                  } else {
                      return 4;
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_31(const int16_t *features, int32_t features_length) {
          if (features[13] < 0) {
              if (features[12] < 2) {
                  return 0;
              } else {
                  if (features[5] < 3) {
                      if (features[0] < 38) {
                          if (features[6] < 1) {
                              return 3;
                          } else {
                              return 2;
                          }
                      } else {
                          if (features[6] < 1) {
                              return 1;
                          } else {
                              return 1;
                          }
                      }
                  } else {
                      return 2;
                  }
              }
          } else {
              if (features[4] < -1) {
                  return 4;
              } else {
                  return 4;
              }
          }
        }


static inline int32_t hvac_rf_tree_32(const int16_t *features, int32_t features_length) {
          if (features[5] < 2) {
              return 0;
          } else {
              if (features[13] < 0) {
                  if (features[11] < -4) {
                      if (features[7] < 43) {
                          if (features[6] < 1) {
                              if (features[0] < 38) {
                                  return 3;
                              } else {
                                  return 1;
                              }
                          } else {
                              if (features[12] < 3) {
                                  return 4;
                              } else {
                                  return 2;
                              }
                          }
                      } else {
                          return 3;
                      }
                  } else {
                      return 2;
                  }
              } else {
                  return 4;
              }
          }
        }


static inline int32_t hvac_rf_tree_33(const int16_t *features, int32_t features_length) {
          if (features[12] < 2) {
              return 0;
          } else {
              if (features[0] < 30) {
                  return 2;
              } else {
                  if (features[5] < 2) {
                      if (features[6] < 1) {
                          if (features[0] < 38) {
                              return 3;
                          } else {
                              return 1;
                          }
                      } else {
                          return 4;
                      }
                  } else {
                      if (features[13] < 0) {
                          if (features[7] < 43) {
                              return 1;
                          } else {
                              return 3;
                          }
                      } else {
                          return 4;
                      }
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_34(const int16_t *features, int32_t features_length) {
          if (features[0] < 38) {
              if (features[4] < -1) {
                  return 3;
              } else {
                  if (features[5] < 2) {
                      return 0;
                  } else {
                      return 2;
                  }
              }
          } else {
              if (features[9] < 0) {
                  if (features[11] < -4) {
                      if (features[6] < 1) {
                          return 1;
                      } else {
                          return 4;
                      }
                  } else {
                      if (features[13] < 0) {
                          return 1;
                      } else {
                          return 4;
                      }
                  }
              } else {
                  if (features[13] < 0) {
                      return 1;
                  } else {
                      return 4;
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_35(const int16_t *features, int32_t features_length) {
          if (features[13] < 0) {
              if (features[11] < -2) {
                  if (features[11] < -4) {
                      if (features[0] < 38) {
                          if (features[4] < -1) {
                              return 3;
                          } else {
                              return 2;
                          }
                      } else {
                          return 1;
                      }
                  } else {
                      if (features[5] < 2) {
                          return 1;
                      } else {
                          return 2;
                      }
                  }
              } else {
                  return 0;
              }
          } else {
              return 4;
          }
        }


static inline int32_t hvac_rf_tree_36(const int16_t *features, int32_t features_length) {
          if (features[12] < 2) {
              return 0;
          } else {
              if (features[5] < 3) {
                  if (features[6] < 1) {
                      if (features[6] < 0) {
                          if (features[0] < 38) {
                              return 3;
                          } else {
                              return 1;
                          }
                      } else {
                          if (features[6] < 1) {
                              if (features[2] < 0) {
                                  if (features[12] < 2) {
                                      if (features[10] < 1) {
                                          if (features[0] < 38) {
                                              return 3;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          if (features[0] < 39) {
                                              return 3;
                                          } else {
                                              return 1;
                                          }
                                      }
                                  } else {
                                      if (features[4] < -2) {
                                          if (features[0] < 37) {
                                              return 3;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          if (features[8] < 0) {
                                              return 1;
                                          } else {
                                              if (features[4] < -1) {
                                                  return 1;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      }
                                  }
                              } else {
                                  if (features[6] < 1) {
                                      if (features[4] < -2) {
                                          if (features[8] < 0) {
                                              if (features[0] < 38) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          if (features[1] < 0) {
                                              if (features[4] < -1) {
                                                  return 1;
                                              } else {
                                                  return 3;
                                              }
                                          } else {
                                              if (features[0] < 40) {
                                                  return 1;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      }
                                  } else {
                                      if (features[7] < 43) {
                                          if (features[7] < 38) {
                                              return 1;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          return 3;
                                      }
                                  }
                              }
                          } else {
                              return 2;
                          }
                      }
                  } else {
                      return 4;
                  }
              } else {
                  if (features[0] < 34) {
                      return 2;
                  } else {
                      return 4;
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_37(const int16_t *features, int32_t features_length) {
          if (features[7] < 26) {
              return 2;
          } else {
              if (features[0] < 32) {
                  return 0;
              } else {
                  if (features[11] < -4) {
                      if (features[13] < 0) {
                          if (features[5] < 2) {
                              if (features[6] < 1) {
                                  if (features[3] < 1) {
                                      if (features[12] < 2) {
                                          if (features[8] < 0) {
                                              if (features[2] < 0) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          if (features[9] < 0) {
                                              if (features[4] < -1) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          } else {
                                              if (features[0] < 38) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      }
                                  } else {
                                      if (features[7] < 43) {
                                          return 1;
                                      } else {
                                          return 3;
                                      }
                                  }
                              } else {
                                  if (features[3] < 1) {
                                      if (features[2] < 0) {
                                          if (features[3] < 0) {
                                              if (features[1] < 0) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          } else {
                                              if (features[1] < 0) {
                                                  return 3;
                                              } else {
                                                  return 3;
                                              }
                                          }
                                      } else {
                                          if (features[1] < 0) {
                                              if (features[13] < -1) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          } else {
                                              if (features[2] < 0) {
                                                  return 1;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      }
                                  } else {
                                      if (features[9] < 0) {
                                          if (features[13] < -1) {
                                              return 1;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          return 1;
                                      }
                                  }
                              }
                          } else {
                              if (features[2] < 0) {
                                  if (features[3] < 1) {
                                      if (features[4] < -1) {
                                          if (features[7] < 43) {
                                              return 1;
                                          } else {
                                              return 3;
                                          }
                                      } else {
                                          if (features[12] < 2) {
                                              if (features[11] < -4) {
                                                  return 1;
                                              } else {
                                                  return 3;
                                              }
                                          } else {
                                              return 1;
                                          }
                                      }
                                  } else {
                                      if (features[8] < 0) {
                                          if (features[0] < 39) {
                                              return 3;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          return 1;
                                      }
                                  }
                              } else {
                                  if (features[10] < 0) {
                                      if (features[7] < 43) {
                                          return 1;
                                      } else {
                                          return 3;
                                      }
                                  } else {
                                      if (features[3] < 1) {
                                          if (features[3] < 0) {
                                              return 1;
                                          } else {
                                              if (features[5] < 2) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      } else {
                                          return 1;
                                      }
                                  }
                              }
                          }
                      } else {
                          return 4;
                      }
                  } else {
                      if (features[7] < 41) {
                          if (features[9] < 0) {
                              if (features[13] < 0) {
                                  return 1;
                              } else {
                                  return 4;
                              }
                          } else {
                              if (features[7] < 40) {
                                  return 1;
                              } else {
                                  if (features[3] < 1) {
                                      if (features[13] < 0) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  } else {
                                      if (features[13] < 0) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  }
                              }
                          }
                      } else {
                          if (features[0] < 38) {
                              return 3;
                          } else {
                              if (features[0] < 41) {
                                  if (features[13] < 0) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              } else {
                                  if (features[13] < 0) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              }
                          }
                      }
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_38(const int16_t *features, int32_t features_length) {
          if (features[6] < 1) {
              if (features[4] < -1) {
                  if (features[4] < -1) {
                      if (features[10] < 1) {
                          if (features[2] < 0) {
                              if (features[7] < 43) {
                                  return 1;
                              } else {
                                  return 3;
                              }
                          } else {
                              if (features[12] < 2) {
                                  if (features[7] < 43) {
                                      return 1;
                                  } else {
                                      return 3;
                                  }
                              } else {
                                  if (features[5] < 2) {
                                      if (features[0] < 38) {
                                          return 3;
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      if (features[10] < 1) {
                                          return 1;
                                      } else {
                                          if (features[11] < -4) {
                                              return 1;
                                          } else {
                                              return 1;
                                          }
                                      }
                                  }
                              }
                          }
                      } else {
                          if (features[8] < 0) {
                              if (features[3] < 1) {
                                  if (features[0] < 38) {
                                      return 3;
                                  } else {
                                      return 1;
                                  }
                              } else {
                                  if (features[7] < 43) {
                                      return 1;
                                  } else {
                                      return 3;
                                  }
                              }
                          } else {
                              if (features[12] < 2) {
                                  if (features[4] < -2) {
                                      if (features[12] < 2) {
                                          return 1;
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      return 3;
                                  }
                              } else {
                                  if (features[3] < 1) {
                                      if (features[0] < 38) {
                                          return 3;
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      if (features[2] < 0) {
                                          if (features[7] < 41) {
                                              return 1;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          return 1;
                                      }
                                  }
                              }
                          }
                      }
                  } else {
                      if (features[0] < 38) {
                          if (features[2] < 0) {
                              return 3;
                          } else {
                              return 2;
                          }
                      } else {
                          return 1;
                      }
                  }
              } else {
                  if (features[0] < 27) {
                      return 2;
                  } else {
                      if (features[6] < 0) {
                          return 0;
                      } else {
                          return 0;
                      }
                  }
              }
          } else {
              return 4;
          }
        }


static inline int32_t hvac_rf_tree_39(const int16_t *features, int32_t features_length) {
          if (features[6] < 1) {
              if (features[12] < 3) {
                  if (features[12] < 2) {
                      return 0;
                  } else {
                      if (features[7] < 43) {
                          if (features[4] < -1) {
                              if (features[12] < 3) {
                                  if (features[11] < -4) {
                                      if (features[2] < 0) {
                                          if (features[4] < -2) {
                                              return 1;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      if (features[11] < -4) {
                                          return 3;
                                      } else {
                                          return 1;
                                      }
                                  }
                              } else {
                                  if (features[13] < -1) {
                                      return 1;
                                  } else {
                                      return 4;
                                  }
                              }
                          } else {
                              return 2;
                          }
                      } else {
                          return 3;
                      }
                  }
              } else {
                  if (features[8] < 0) {
                      return 1;
                  } else {
                      return 2;
                  }
              }
          } else {
              return 4;
          }
        }


static inline int32_t hvac_rf_tree_40(const int16_t *features, int32_t features_length) {
          if (features[13] < 0) {
              if (features[6] < 0) {
                  if (features[12] < 2) {
                      return 0;
                  } else {
                      return 3;
                  }
              } else {
                  if (features[8] < 0) {
                      if (features[1] < 0) {
                          if (features[2] < 0) {
                              if (features[0] < 38) {
                                  if (features[3] < 1) {
                                      return 3;
                                  } else {
                                      if (features[2] < 0) {
                                          return 0;
                                      } else {
                                          return 3;
                                      }
                                  }
                              } else {
                                  return 1;
                              }
                          } else {
                              if (features[7] < 43) {
                                  return 1;
                              } else {
                                  return 3;
                              }
                          }
                      } else {
                          if (features[2] < 0) {
                              if (features[2] < 0) {
                                  if (features[5] < 2) {
                                      if (features[8] < 0) {
                                          if (features[7] < 44) {
                                              return 1;
                                          } else {
                                              return 3;
                                          }
                                      } else {
                                          if (features[5] < 2) {
                                              if (features[4] < -1) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          } else {
                                              if (features[0] < 38) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      }
                                  } else {
                                      if (features[0] < 38) {
                                          return 3;
                                      } else {
                                          return 1;
                                      }
                                  }
                              } else {
                                  if (features[8] < 0) {
                                      if (features[6] < 0) {
                                          if (features[3] < 1) {
                                              if (features[0] < 38) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          if (features[5] < 3) {
                                              if (features[5] < 2) {
                                                  return 1;
                                              } else {
                                                  return 1;
                                              }
                                          } else {
                                              return 1;
                                          }
                                      }
                                  } else {
                                      if (features[2] < 0) {
                                          return 1;
                                      } else {
                                          return 4;
                                      }
                                  }
                              }
                          } else {
                              return 2;
                          }
                      }
                  } else {
                      if (features[11] < -4) {
                          return 2;
                      } else {
                          return 2;
                      }
                  }
              }
          } else {
              return 4;
          }
        }


static inline int32_t hvac_rf_tree_41(const int16_t *features, int32_t features_length) {
          if (features[11] < -2) {
              if (features[7] < 32) {
                  return 2;
              } else {
                  if (features[6] < 1) {
                      if (features[5] < 2) {
                          if (features[1] < 0) {
                              if (features[8] < 0) {
                                  if (features[0] < 39) {
                                      return 3;
                                  } else {
                                      return 1;
                                  }
                              } else {
                                  if (features[0] < 38) {
                                      return 3;
                                  } else {
                                      return 1;
                                  }
                              }
                          } else {
                              if (features[1] < 0) {
                                  if (features[3] < 1) {
                                      if (features[8] < 0) {
                                          if (features[6] < 1) {
                                              if (features[7] < 42) {
                                                  return 1;
                                              } else {
                                                  return 3;
                                              }
                                          } else {
                                              if (features[13] < -1) {
                                                  return 3;
                                              } else {
                                                  return 1;
                                              }
                                          }
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      if (features[4] < -2) {
                                          if (features[0] < 38) {
                                              return 3;
                                          } else {
                                              return 1;
                                          }
                                      } else {
                                          if (features[0] < 38) {
                                              return 3;
                                          } else {
                                              return 1;
                                          }
                                      }
                                  }
                              } else {
                                  if (features[3] < 0) {
                                      if (features[5] < 2) {
                                          return 1;
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      return 1;
                                  }
                              }
                          }
                      } else {
                          if (features[7] < 43) {
                              return 1;
                          } else {
                              return 3;
                          }
                      }
                  } else {
                      return 4;
                  }
              }
          } else {
              return 0;
          }
        }


static inline int32_t hvac_rf_tree_42(const int16_t *features, int32_t features_length) {
          if (features[5] < 2) {
              return 0;
          } else {
              if (features[0] < 30) {
                  return 2;
              } else {
                  if (features[6] < 1) {
                      if (features[0] < 38) {
                          return 3;
                      } else {
                          return 1;
                      }
                  } else {
                      return 4;
                  }
              }
          }
        }


static inline int32_t hvac_rf_tree_43(const int16_t *features, int32_t features_length) {
          if (features[13] < 0) {
              if (features[7] < 34) {
                  if (features[7] < 26) {
                      return 2;
                  } else {
                      if (features[8] < 0) {
                          return 0;
                      } else {
                          return 0;
                      }
                  }
              } else {
                  if (features[0] < 38) {
                      return 3;
                  } else {
                      if (features[0] < 43) {
                          return 1;
                      } else {
                          return 1;
                      }
                  }
              }
          } else {
              return 4;
          }
        }


static inline int32_t hvac_rf_tree_44(const int16_t *features, int32_t features_length) {
          if (features[0] < 38) {
              if (features[0] < 27) {
                  return 2;
              } else {
                  if (features[5] < 2) {
                      return 0;
                  } else {
                      return 3;
                  }
              }
          } else {
              if (features[13] < 0) {
                  return 1;
              } else {
                  return 4;
              }
          }
        }


static inline int32_t hvac_rf_tree_45(const int16_t *features, int32_t features_length) {
          if (features[4] < -1) {
              if (features[12] < 2) {
                  if (features[13] < 0) {
                      if (features[0] < 38) {
                          return 3;
                      } else {
                          return 1;
                      }
                  } else {
                      return 4;
                  }
              } else {
                  if (features[13] < 0) {
                      if (features[11] < -3) {
                          if (features[6] < 0) {
                              if (features[0] < 38) {
                                  return 3;
                              } else {
                                  return 1;
                              }
                          } else {
                              if (features[2] < 0) {
                                  if (features[10] < 1) {
                                      return 1;
                                  } else {
                                      return 1;
                                  }
                              } else {
                                  return 1;
                              }
                          }
                      } else {
                          return 2;
                      }
                  } else {
                      return 4;
                  }
              }
          } else {
              if (features[11] < -2) {
                  if (features[0] < 34) {
                      return 2;
                  } else {
                      return 4;
                  }
              } else {
                  return 0;
              }
          }
        }


static inline int32_t hvac_rf_tree_46(const int16_t *features, int32_t features_length) {
          if (features[13] < 0) {
              if (features[7] < 43) {
                  if (features[4] < -1) {
                      if (features[0] < 37) {
                          if (features[13] < 0) {
                              return 2;
                          } else {
                              return 2;
                          }
                      } else {
                          if (features[1] < 0) {
                              return 1;
                          } else {
                              return 4;
                          }
                      }
                  } else {
                      if (features[12] < 2) {
                          return 0;
                      } else {
                          return 2;
                      }
                  }
              } else {
                  if (features[7] < 43) {
                      return 3;
                  } else {
                      return 3;
                  }
              }
          } else {
              return 4;
          }
        }


static inline int32_t hvac_rf_tree_47(const int16_t *features, int32_t features_length) {
          if (features[12] < 2) {
              return 0;
          } else {
              if (features[6] < 1) {
                  if (features[11] < -4) {
                      if (features[2] < 0) {
                          if (features[5] < 2) {
                              if (features[10] < 1) {
                                  if (features[0] < 39) {
                                      return 3;
                                  } else {
                                      return 1;
                                  }
                              } else {
                                  if (features[5] < 2) {
                                      if (features[1] < 0) {
                                          if (features[9] < 0) {
                                              return 1;
                                          } else {
                                              return 3;
                                          }
                                      } else {
                                          if (features[6] < 0) {
                                              return 3;
                                          } else {
                                              if (features[7] < 43) {
                                                  return 1;
                                              } else {
                                                  return 3;
                                              }
                                          }
                                      }
                                  } else {
                                      if (features[7] < 42) {
                                          return 1;
                                      } else {
                                          return 1;
                                      }
                                  }
                              }
                          } else {
                              if (features[0] < 38) {
                                  return 3;
                              } else {
                                  return 1;
                              }
                          }
                      } else {
                          if (features[7] < 43) {
                              if (features[1] < 0) {
                                  return 1;
                              } else {
                                  return 2;
                              }
                          } else {
                              return 3;
                          }
                      }
                  } else {
                      if (features[7] < 26) {
                          return 2;
                      } else {
                          return 1;
                      }
                  }
              } else {
                  return 4;
              }
          }
        }


static inline int32_t hvac_rf_tree_48(const int16_t *features, int32_t features_length) {
          if (features[13] < 0) {
              if (features[12] < 2) {
                  return 0;
              } else {
                  if (features[0] < 30) {
                      return 2;
                  } else {
                      if (features[0] < 38) {
                          return 3;
                      } else {
                          if (features[6] < 2) {
                              return 1;
                          } else {
                              return 4;
                          }
                      }
                  }
              }
          } else {
              return 4;
          }
        }


static inline int32_t hvac_rf_tree_49(const int16_t *features, int32_t features_length) {
          if (features[11] < -2) {
              if (features[6] < 1) {
                  if (features[4] < -1) {
                      if (features[1] < 0) {
                          if (features[3] < 1) {
                              if (features[7] < 42) {
                                  return 1;
                              } else {
                                  return 3;
                              }
                          } else {
                              if (features[0] < 38) {
                                  return 3;
                              } else {
                                  return 1;
                              }
                          }
                      } else {
                          if (features[8] < 0) {
                              if (features[10] < 1) {
                                  if (features[2] < 0) {
                                      if (features[0] < 38) {
                                          return 3;
                                      } else {
                                          return 1;
                                      }
                                  } else {
                                      if (features[7] < 44) {
                                          return 1;
                                      } else {
                                          return 3;
                                      }
                                  }
                              } else {
                                  if (features[6] < 1) {
                                      if (features[12] < 2) {
                                          return 1;
                                      } else {
                                          if (features[0] < 39) {
                                              return 1;
                                          } else {
                                              return 1;
                                          }
                                      }
                                  } else {
                                      return 1;
                                  }
                              }
                          } else {
                              if (features[8] < 0) {
                                  if (features[7] < 43) {
                                      return 1;
                                  } else {
                                      return 3;
                                  }
                              } else {
                                  return 2;
                              }
                          }
                      }
                  } else {
                      return 2;
                  }
              } else {
                  return 4;
              }
          } else {
              return 0;
          }
        }


int32_t hvac_rf_predict(const int16_t *features, int32_t features_length) {

        int32_t votes[5] = {0,};
        int32_t _class = -1;

        _class = hvac_rf_tree_0(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_1(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_2(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_3(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_4(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_5(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_6(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_7(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_8(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_9(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_10(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_11(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_12(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_13(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_14(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_15(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_16(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_17(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_18(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_19(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_20(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_21(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_22(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_23(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_24(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_25(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_26(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_27(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_28(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_29(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_30(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_31(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_32(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_33(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_34(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_35(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_36(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_37(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_38(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_39(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_40(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_41(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_42(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_43(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_44(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_45(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_46(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_47(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_48(features, features_length); votes[_class] += 1;
    _class = hvac_rf_tree_49(features, features_length); votes[_class] += 1;

        int32_t most_voted_class = -1;
        int32_t most_voted_votes = 0;
        for (int32_t i=0; i<5; i++) {

            if (votes[i] > most_voted_votes) {
                most_voted_class = i;
                most_voted_votes = votes[i];
            }
        }
        return most_voted_class;
    }


int hvac_rf_predict_proba(const int16_t *features, int32_t features_length, float *out, int out_length) {

        int32_t _class = -1;

        for (int i=0; i<out_length; i++) {
            out[i] = 0.0f;
        }

        _class = hvac_rf_tree_0(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_1(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_2(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_3(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_4(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_5(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_6(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_7(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_8(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_9(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_10(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_11(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_12(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_13(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_14(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_15(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_16(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_17(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_18(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_19(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_20(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_21(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_22(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_23(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_24(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_25(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_26(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_27(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_28(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_29(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_30(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_31(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_32(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_33(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_34(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_35(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_36(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_37(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_38(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_39(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_40(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_41(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_42(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_43(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_44(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_45(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_46(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_47(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_48(features, features_length); out[_class] += 1.0f;
    _class = hvac_rf_tree_49(features, features_length); out[_class] += 1.0f;

        // compute mean
        for (int i=0; i<out_length; i++) {
            out[i] = out[i] / 50;
        }
        return 0;
    }
