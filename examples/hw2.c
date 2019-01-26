
/* Name, hw2.c, CS 24000, Fall 2018
 * Last updated September 6, 2018
 */

/* Add any includes here */
#include "hw2.h"

#include <stdio.h>
#include <string.h>

/* Define any global variables here */

int g_product_count = 0;
char g_product_name[MAX_RECORDS][MAX_PRODUCT_LEN] = {{0}, {0}};
float g_unit_price[MAX_RECORDS] = {0};
int g_availability[MAX_RECORDS][STORES] = {0};

/*
 * This function takes a file name, which corresponds to a table of
 * information about various products, their price, and availability
 * at different stores, which will be read into the global variables in
 * global variables
 */

int input_tables(char *file_name) {
  FILE * file_in = fopen(file_name, "r");

  if (file_in == NULL) {
    return FILE_READ_ERROR; /* Real comment besides code on line 30 */
  }

  int counter = 0;
  while (!feof(file_in)) {
    if (fscanf(file_in, "%[^,],$%f,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",
       g_product_name[counter], &g_unit_price[counter],
       &g_availability[counter][0], &g_availability[counter][1],
       &g_availability[counter][2], &g_availability[counter][3],
       &g_availability[counter][4], &g_availability[counter][5],
       &g_availability[counter][6], &g_availability[counter][7],
       &g_availability[counter][8], &g_availability[counter][9]) != 12) {

      fclose(file_in);
      g_product_count = counter;
      return RECORD_ERROR;
    }

    counter++;
  }

  g_product_count = counter;
  fclose(file_in);
  return counter;
} /* input_tables() */

/*
 * This function takes in a product name and returns that products
 * unit price as a float
 */

float unit_price(char *product_name) {
  for (int i = 0; i < g_product_count; i++) {
    if (!strcmp(product_name, g_product_name[i])) {
      return g_unit_price[i];
    }
  }
  return NO_SUCH_PRODUCT;
} /* unit_price() */

/*
 * This function returns the net worth for a store which is calculated
 * by finding the net worth of every item the store has in stock
 * and adding it up
 */

float net_worth(int store_number) {
  if ((store_number < 0) || (store_number >= STORES)) {
    return OUT_OF_BOUNDS;
  }

  float total_worth = 0;
  for (int i = 0; i < g_product_count; i++) {
    total_worth += g_unit_price[i] * g_availability[i][store_number];
  }

  return total_worth;
} /* net_worth() */

/*
 * Given a certain store, this function will calculate the net worth of
 * every product in the store, then return the maximum net product worth
 * as a float
 */

float max_net_product(int store_number) {
  if ((store_number < 0) || (store_number >= STORES)) {
    return OUT_OF_BOUNDS;
  }

  float max_net_product = 0;
  float current_net_product = 0;
  for (int i = 0; i < g_product_count; i++) {
    current_net_product = g_unit_price[i] * g_availability[i][store_number];
    if (current_net_product > max_net_product) {
      max_net_product = current_net_product;
    }
  }

  return max_net_product;
} /* max_net_product() */

/*
 * This function finds the product with the most number in stock
 * and returns that stores index
 */

int max_prod_availability(char *product_name) {
  int product_index = -1;
  for (int i = 0; i < g_product_count; i++) {
    if (!strcmp(product_name, g_product_name[i])) {
      product_index = i;
      break;
    }
  }

  if (product_index == -1) {
    return NO_SUCH_PRODUCT;
  }

  int max_availability = 0;
  int max_availability_store_index = 0;
  for (int i = 0; i < STORES; i++) {
    if (g_availability[product_index][i] > max_availability) {
      max_availability = g_availability[product_index][i];
      max_availability_store_index = i;
    }
  }

  return max_availability_store_index;
} /* max_prod_availability() */

/*
 * Find the store that has the most total number of items in stock
 * and return the index of that store
 */

int max_store_availability(int store_number) {
  if ((store_number < 0) || (store_number >= STORES)) {
    return OUT_OF_BOUNDS;
  }

  int max_product_available = 0;
  int max_product_index = 0;
  for (int i = 0; i < g_product_count; i++) {
    if (g_availability[i][store_number] > max_product_available) {
      max_product_available = g_availability[i][store_number];
      max_product_index = i;
    }
  }

  return max_product_index;
} /* max_store_availability() */

/*
 * Output tables will output some of the calculated data into a file
 * for stores between start_store_number and end_store_number
 */

int output_tables(char *filename, int start_store_number,
                  int end_store_number) {
  FILE * file_out = fopen(filename, "w");

  if (file_out == NULL) {
    return FILE_WRITE_ERROR;
  }

  if ((start_store_number < 0) || (start_store_number >= STORES)) {
    fclose(file_out);
    return OUT_OF_BOUNDS;
  }

  if ((end_store_number < 0) || (end_store_number >= STORES)) {
    fclose(file_out);
    return OUT_OF_BOUNDS;
  }

  for (int product_index = 0; product_index < g_product_count;
       product_index++) {
    fprintf(file_out, "%s,$%.2f", g_product_name[product_index],
                                  g_unit_price[product_index]);

    for (int store_index = start_store_number;
         store_index <= end_store_number; store_index++) {
      fprintf(file_out, ",%d", g_availability[product_index][store_index]);
    }

    fprintf(file_out, "\n");
  }

  fclose(file_out);
  return OK;
} /* output_tables() */
