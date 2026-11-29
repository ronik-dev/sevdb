#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SEVDB_MAX_VECTOR_DIMENSIONS 4096

// ==========================================
// == VECTOR LIFECYCLE & OPERATIONS        ==
// ==========================================
  
/**
 * @brief Allocates and initializes a new vector on the heap.
 * 
 * @param id The unique identifier for this vector.
 * @param dimensions The number of components in the vector. Must be > 0.
 * @param components Pointer to a float array containing the vector data. 
 *                   The data is copied internally, so the caller can safely free their own array after this call.
 * @param result Pointer to a variable where the newly allocated vector will be written.
 * @return sevdb_state (SEVDB_OK on success, SEVDB_ERROR_INVALID_ARGUMENT, or SEVDB_ERROR_OUT_OF_MEMORY).
 */
sevdb_state sevdb_vector_create(uint32_t id, uint32_t dimensions, const float components[dimensions], sevdb_vector **result);

/**
 * @brief Safely frees the memory associated with a vector.
 * 
 * @param v Pointer to the vector to destroy. Safely handles NULL.
 */
void sevdb_vector_destroy(sevdb_vector *v);

// --- Vector Getters ---
// these assume a valid, non-NULL object; passing NULL is a programmer error, not a runtime condition
uint32_t sevdb_vector_get_id(const sevdb_vector *v);
uint32_t sevdb_vector_get_dimensions(const sevdb_vector *v);
const float* sevdb_vector_get_components(const sevdb_vector *v);


// ==========================================
// == DATABASE LIFECYCLE & OPERATIONS      ==
// ==========================================
  
/**
 * @brief Allocates and initializes a new vector database.
 * 
 * @param capacity The maximum number of vectors this database can store.
 * @param result Pointer to a variable where the newly allocated database will be written.
 * @return sevdb_state (SEVDB_OK on success, SEVDB_ERROR_INVALID_ARGUMENT, or SEVDB_ERROR_OUT_OF_MEMORY).
 */
sevdb_state sevdb_db_create(uint32_t capacity, sevdb_database **result);

/**
 * @brief Destroys the database and frees ALL vectors stored within it.
 * 
 * @param db Pointer to the database. Safely handles NULL.
 */
void sevdb_db_destroy(sevdb_database *db);
 
// --- Database Getters ---
// these assume a valid, non-NULL object; passing NULL is a programmer error, not a runtime condition
uint32_t sevdb_db_get_capacity(const sevdb_database *db);
uint32_t sevdb_db_get_count(const sevdb_database *db);

// --- Database Setters 
sevdb_state sevdb_db_increase_capacity(sevdb_database *db, uint32_t increase);

/**
 * @brief Inserts a vector into the database.
 * 
 * @param db Pointer to the database instance.
 * @param v Pointer to the vector to insert. 
 *
 * @note **Ownership Transfer:** If successful, the database assumes ownership of the vector's memory. 
 *       Do not manually call sevdb_vector_destroy on it.
 * 
 * @note **Vector ID uniqueness:** The database rejects vectors with duplicate ids.
 *       This means that if you wish to destroy a rejected vector, you should do it manually, and not through the database.
 *
 * @return sevdb_state (SEVDB_OK on success, SEVDB_ERROR_DATABASE_FULL, SEVDB_ERROR_DUPLICATE_ID, etc.).
 */
sevdb_state sevdb_db_push_vector(sevdb_database *db, sevdb_vector *v);

/**
 * @brief Retrieves a vector from the database by its ID.
 * 
 * @param db Pointer to the database instance.
 * @param id The identifier of the vector to retrieve.
 * @return A pointer to the vector, or NULL if the ID is not found. 
 *         The database retains ownership of the returned memory.
 */
sevdb_vector* sevdb_db_get_vector_by_id(sevdb_database *db, uint32_t id);

/**
 * @brief Removes a vector from the database by its ID and frees its memory.
 * 
 * @param db Pointer to the database instance.
 * @param id The identifier of the vector to remove.
 *
 * @return sevdb_state (SEVDB_OK on success, SEVDB_ERROR_NOT_FOUND if the ID does not exist, etc.).
 */
sevdb_state sevdb_db_remove_vector_by_id(sevdb_database *db, uint32_t id);

/**
 * @brief Performs a Top-K similarity search using Cosine Similarity.
 * 
 * @param db Pointer to the database to search.
 * @param v The target vector to compare against.
 * @param k The maximum number of similar vectors to return.
 * @param out_result_count Pointer to a variable where the actual number of vectors found will be written.
 * @param out_results A caller-allocated array of sevdb_similarity_scored_vector (size >= k) that will be populated with the best matches.
 * @return sevdb_state (SEVDB_OK on success, SEVDB_ERROR_INVALID_ARGUMENT, or SEVDB_ERROR_OUT_OF_MEMORY).
 */
sevdb_state sevdb_db_search_k_similar_vectors(sevdb_database *db, const sevdb_vector* v, int k, int* out_result_count, sevdb_similarity_scored_vector out_results[k]);


// ==========================================
// == DATABASE PERSISTENCE                 ==
// ==========================================

/*
 * SEVDB file format v1
 *
 * Header:
 *   char[5]    magic = "SEVDB"
 *   uint32_t   version = 1
 *   uint32_t   capacity
 *   uint32_t   count
 *
 * Vector:
 *   uint32_t   id
 *   uint32_t   dimensions
 *   float      components[dimensions]
 *
 * Footer:
 *   uint32_t   crc32_checksum 
 */

/**
 * @brief Serializes the entire database state to a binary file on disk.
 * 
 * @param db The database to serialize.
 * @param path The filepath where the binary file will be created/overwritten.
 * @return True on success, False if file operations fail.
 */
bool sevdb_db_serialize(sevdb_database *db, const char *path);

/**
 * @brief Deserializes a binary database file from disk into memory.
 * 
 * @param path The filepath of the binary file to read.
 * @return A pointer to the reconstructed database, or NULL on failure.
 */
sevdb_database* sevdb_db_deserialize(const char *path);


#ifdef __cplusplus
}
#endif
