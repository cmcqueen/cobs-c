/*****************************************************************************
 *
 * \file test-cobsr.c
 *
 * \brief Unit Tests for COBS/R
 *
 ****************************************************************************/


/*****************************************************************************
 * Includes
 ****************************************************************************/

#include "cobsr.h"

#include "unity.h"

#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>         /* For memset() */


/*****************************************************************************
 * Defines
 ****************************************************************************/

#ifndef FALSE
#define FALSE       (0)
#endif

#ifndef TRUE
#define TRUE        (!FALSE)
#endif

#ifndef dimof
#define dimof(X)    (sizeof(X)/sizeof((X)[0]))
#endif

#ifndef MIN
#define MIN(A, B)   (((A) < (B)) ? (A) : (B))
#endif

/*****************************************************************************
 * Tables
 ****************************************************************************/

typedef struct
{
    const uint8_t * data_ptr;
    size_t          data_len;
    const uint8_t * encoded_ptr;
    size_t          encoded_len;
    const char *    description_ptr;
} data_info;

static const data_info cobsr_tests[] =
{
    { "", 0,
        "\x01", 1, "Empty" },
    { "1", 1,
        "1", 1, "1 large non-zero byte" },
    { "\x02", 1,
        "\x02", 1, "1 borderline large non-zero byte" },
    { "\x01", 1,
        "\x02\x01", 2, "1 small non-zero byte" },
    { "12345", 5,
        "51234", 5, "5 non-zero bytes" },
    { "12345\x00""6789", 10,
        "\x06""123459678", 10, "Zero in middle" },
    { "\x00""12345\x00\x06\x07\x08\x01", 11,
        "\x01\x06""12345\x05""\x06\x07\x08\x01", 12, "Zero at start and middle" },
    { "12345\x00""6789\x00", 11,
        "\x06""12345\x05""6789\x01", 12, "Zero at start and end" },
    { "\x00", 1,
        "\x01\x01", 2, "1 zero byte" },
    { "\x00\x00", 2,
        "\x01\x01\x01", 3, "2 zero bytes" },
    { "\x00\x00\x00", 3,
        "\x01\x01\x01\x01", 4, "3 zero bytes" },
    { "a\x02", 2,
        "\x03""a\x02", 3, "Final byte just too small to replace length code" },
    { "a\x03", 2,
        "\x03""a", 2, "Final byte just large enough to replace length code" },
    { "a\xFF", 2,
        "\xFF""a", 2, "Final byte is largest value" },
    { "\x05\x04\x03\x02\x01", 5,
        "\x06\x05\x04\x03\x02\x01", 6, "5 small non-zero bytes" },
    { "12345\x00\x04\x03\x02\x01", 10,
        "\x06""12345\x05\x04\x03\x02\x01", 11, "Zero in middle, small final byte" },
    {
        "\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0A\x0B\x0C\x0D\x0E\x0F"
        "\x10\x11\x12\x13\x14\x15\x16\x17\x18\x19\x1A\x1B\x1C\x1D\x1E\x1F"
        "\x20\x21\x22\x23\x24\x25\x26\x27\x28\x29\x2A\x2B\x2C\x2D\x2E\x2F"
        "\x30\x31\x32\x33\x34\x35\x36\x37\x38\x39\x3A\x3B\x3C\x3D\x3E\x3F"
        "\x40\x41\x42\x43\x44\x45\x46\x47\x48\x49\x4A\x4B\x4C\x4D\x4E\x4F"
        "\x50\x51\x52\x53\x54\x55\x56\x57\x58\x59\x5A\x5B\x5C\x5D\x5E\x5F"
        "\x60\x61\x62\x63\x64\x65\x66\x67\x68\x69\x6A\x6B\x6C\x6D\x6E\x6F"
        "\x70\x71\x72\x73\x74\x75\x76\x77\x78\x79\x7A\x7B\x7C\x7D\x7E\x7F"
        "\x80\x81\x82\x83\x84\x85\x86\x87\x88\x89\x8A\x8B\x8C\x8D\x8E\x8F"
        "\x90\x91\x92\x93\x94\x95\x96\x97\x98\x99\x9A\x9B\x9C\x9D\x9E\x9F"
        "\xA0\xA1\xA2\xA3\xA4\xA5\xA6\xA7\xA8\xA9\xAA\xAB\xAC\xAD\xAE\xAF"
        "\xB0\xB1\xB2\xB3\xB4\xB5\xB6\xB7\xB8\xB9\xBA\xBB\xBC\xBD\xBE\xBF"
        "\xC0\xC1\xC2\xC3\xC4\xC5\xC6\xC7\xC8\xC9\xCA\xCB\xCC\xCD\xCE\xCF"
        "\xD0\xD1\xD2\xD3\xD4\xD5\xD6\xD7\xD8\xD9\xDA\xDB\xDC\xDD\xDE\xDF"
        "\xE0\xE1\xE2\xE3\xE4\xE5\xE6\xE7\xE8\xE9\xEA\xEB\xEC\xED\xEE\xEF"
        "\xF0\xF1\xF2\xF3\xF4\xF5\xF6\xF7\xF8\xF9\xFA\xFB\xFC\xFD", 253,
        "\xFE"
        "\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0A\x0B\x0C\x0D\x0E\x0F"
        "\x10\x11\x12\x13\x14\x15\x16\x17\x18\x19\x1A\x1B\x1C\x1D\x1E\x1F"
        "\x20\x21\x22\x23\x24\x25\x26\x27\x28\x29\x2A\x2B\x2C\x2D\x2E\x2F"
        "\x30\x31\x32\x33\x34\x35\x36\x37\x38\x39\x3A\x3B\x3C\x3D\x3E\x3F"
        "\x40\x41\x42\x43\x44\x45\x46\x47\x48\x49\x4A\x4B\x4C\x4D\x4E\x4F"
        "\x50\x51\x52\x53\x54\x55\x56\x57\x58\x59\x5A\x5B\x5C\x5D\x5E\x5F"
        "\x60\x61\x62\x63\x64\x65\x66\x67\x68\x69\x6A\x6B\x6C\x6D\x6E\x6F"
        "\x70\x71\x72\x73\x74\x75\x76\x77\x78\x79\x7A\x7B\x7C\x7D\x7E\x7F"
        "\x80\x81\x82\x83\x84\x85\x86\x87\x88\x89\x8A\x8B\x8C\x8D\x8E\x8F"
        "\x90\x91\x92\x93\x94\x95\x96\x97\x98\x99\x9A\x9B\x9C\x9D\x9E\x9F"
        "\xA0\xA1\xA2\xA3\xA4\xA5\xA6\xA7\xA8\xA9\xAA\xAB\xAC\xAD\xAE\xAF"
        "\xB0\xB1\xB2\xB3\xB4\xB5\xB6\xB7\xB8\xB9\xBA\xBB\xBC\xBD\xBE\xBF"
        "\xC0\xC1\xC2\xC3\xC4\xC5\xC6\xC7\xC8\xC9\xCA\xCB\xCC\xCD\xCE\xCF"
        "\xD0\xD1\xD2\xD3\xD4\xD5\xD6\xD7\xD8\xD9\xDA\xDB\xDC\xDD\xDE\xDF"
        "\xE0\xE1\xE2\xE3\xE4\xE5\xE6\xE7\xE8\xE9\xEA\xEB\xEC\xED\xEE\xEF"
        "\xF0\xF1\xF2\xF3\xF4\xF5\xF6\xF7\xF8\xF9\xFA\xFB\xFC\xFD", 254, "Bytes 1 to 253" },
    {
        "\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0A\x0B\x0C\x0D\x0E\x0F"
        "\x10\x11\x12\x13\x14\x15\x16\x17\x18\x19\x1A\x1B\x1C\x1D\x1E\x1F"
        "\x20\x21\x22\x23\x24\x25\x26\x27\x28\x29\x2A\x2B\x2C\x2D\x2E\x2F"
        "\x30\x31\x32\x33\x34\x35\x36\x37\x38\x39\x3A\x3B\x3C\x3D\x3E\x3F"
        "\x40\x41\x42\x43\x44\x45\x46\x47\x48\x49\x4A\x4B\x4C\x4D\x4E\x4F"
        "\x50\x51\x52\x53\x54\x55\x56\x57\x58\x59\x5A\x5B\x5C\x5D\x5E\x5F"
        "\x60\x61\x62\x63\x64\x65\x66\x67\x68\x69\x6A\x6B\x6C\x6D\x6E\x6F"
        "\x70\x71\x72\x73\x74\x75\x76\x77\x78\x79\x7A\x7B\x7C\x7D\x7E\x7F"
        "\x80\x81\x82\x83\x84\x85\x86\x87\x88\x89\x8A\x8B\x8C\x8D\x8E\x8F"
        "\x90\x91\x92\x93\x94\x95\x96\x97\x98\x99\x9A\x9B\x9C\x9D\x9E\x9F"
        "\xA0\xA1\xA2\xA3\xA4\xA5\xA6\xA7\xA8\xA9\xAA\xAB\xAC\xAD\xAE\xAF"
        "\xB0\xB1\xB2\xB3\xB4\xB5\xB6\xB7\xB8\xB9\xBA\xBB\xBC\xBD\xBE\xBF"
        "\xC0\xC1\xC2\xC3\xC4\xC5\xC6\xC7\xC8\xC9\xCA\xCB\xCC\xCD\xCE\xCF"
        "\xD0\xD1\xD2\xD3\xD4\xD5\xD6\xD7\xD8\xD9\xDA\xDB\xDC\xDD\xDE\xDF"
        "\xE0\xE1\xE2\xE3\xE4\xE5\xE6\xE7\xE8\xE9\xEA\xEB\xEC\xED\xEE\xEF"
        "\xF0\xF1\xF2\xF3\xF4\xF5\xF6\xF7\xF8\xF9\xFA\xFB\xFC\xFD\xFE", 254,
        "\xFF"
        "\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0A\x0B\x0C\x0D\x0E\x0F"
        "\x10\x11\x12\x13\x14\x15\x16\x17\x18\x19\x1A\x1B\x1C\x1D\x1E\x1F"
        "\x20\x21\x22\x23\x24\x25\x26\x27\x28\x29\x2A\x2B\x2C\x2D\x2E\x2F"
        "\x30\x31\x32\x33\x34\x35\x36\x37\x38\x39\x3A\x3B\x3C\x3D\x3E\x3F"
        "\x40\x41\x42\x43\x44\x45\x46\x47\x48\x49\x4A\x4B\x4C\x4D\x4E\x4F"
        "\x50\x51\x52\x53\x54\x55\x56\x57\x58\x59\x5A\x5B\x5C\x5D\x5E\x5F"
        "\x60\x61\x62\x63\x64\x65\x66\x67\x68\x69\x6A\x6B\x6C\x6D\x6E\x6F"
        "\x70\x71\x72\x73\x74\x75\x76\x77\x78\x79\x7A\x7B\x7C\x7D\x7E\x7F"
        "\x80\x81\x82\x83\x84\x85\x86\x87\x88\x89\x8A\x8B\x8C\x8D\x8E\x8F"
        "\x90\x91\x92\x93\x94\x95\x96\x97\x98\x99\x9A\x9B\x9C\x9D\x9E\x9F"
        "\xA0\xA1\xA2\xA3\xA4\xA5\xA6\xA7\xA8\xA9\xAA\xAB\xAC\xAD\xAE\xAF"
        "\xB0\xB1\xB2\xB3\xB4\xB5\xB6\xB7\xB8\xB9\xBA\xBB\xBC\xBD\xBE\xBF"
        "\xC0\xC1\xC2\xC3\xC4\xC5\xC6\xC7\xC8\xC9\xCA\xCB\xCC\xCD\xCE\xCF"
        "\xD0\xD1\xD2\xD3\xD4\xD5\xD6\xD7\xD8\xD9\xDA\xDB\xDC\xDD\xDE\xDF"
        "\xE0\xE1\xE2\xE3\xE4\xE5\xE6\xE7\xE8\xE9\xEA\xEB\xEC\xED\xEE\xEF"
        "\xF0\xF1\xF2\xF3\xF4\xF5\xF6\xF7\xF8\xF9\xFA\xFB\xFC\xFD\xFE", 255, "Bytes 1 to 254" },
    {
        "\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0A\x0B\x0C\x0D\x0E\x0F"
        "\x10\x11\x12\x13\x14\x15\x16\x17\x18\x19\x1A\x1B\x1C\x1D\x1E\x1F"
        "\x20\x21\x22\x23\x24\x25\x26\x27\x28\x29\x2A\x2B\x2C\x2D\x2E\x2F"
        "\x30\x31\x32\x33\x34\x35\x36\x37\x38\x39\x3A\x3B\x3C\x3D\x3E\x3F"
        "\x40\x41\x42\x43\x44\x45\x46\x47\x48\x49\x4A\x4B\x4C\x4D\x4E\x4F"
        "\x50\x51\x52\x53\x54\x55\x56\x57\x58\x59\x5A\x5B\x5C\x5D\x5E\x5F"
        "\x60\x61\x62\x63\x64\x65\x66\x67\x68\x69\x6A\x6B\x6C\x6D\x6E\x6F"
        "\x70\x71\x72\x73\x74\x75\x76\x77\x78\x79\x7A\x7B\x7C\x7D\x7E\x7F"
        "\x80\x81\x82\x83\x84\x85\x86\x87\x88\x89\x8A\x8B\x8C\x8D\x8E\x8F"
        "\x90\x91\x92\x93\x94\x95\x96\x97\x98\x99\x9A\x9B\x9C\x9D\x9E\x9F"
        "\xA0\xA1\xA2\xA3\xA4\xA5\xA6\xA7\xA8\xA9\xAA\xAB\xAC\xAD\xAE\xAF"
        "\xB0\xB1\xB2\xB3\xB4\xB5\xB6\xB7\xB8\xB9\xBA\xBB\xBC\xBD\xBE\xBF"
        "\xC0\xC1\xC2\xC3\xC4\xC5\xC6\xC7\xC8\xC9\xCA\xCB\xCC\xCD\xCE\xCF"
        "\xD0\xD1\xD2\xD3\xD4\xD5\xD6\xD7\xD8\xD9\xDA\xDB\xDC\xDD\xDE\xDF"
        "\xE0\xE1\xE2\xE3\xE4\xE5\xE6\xE7\xE8\xE9\xEA\xEB\xEC\xED\xEE\xEF"
        "\xF0\xF1\xF2\xF3\xF4\xF5\xF6\xF7\xF8\xF9\xFA\xFB\xFC\xFD\xFE\xFF", 255,
        "\xFF"
        "\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0A\x0B\x0C\x0D\x0E\x0F"
        "\x10\x11\x12\x13\x14\x15\x16\x17\x18\x19\x1A\x1B\x1C\x1D\x1E\x1F"
        "\x20\x21\x22\x23\x24\x25\x26\x27\x28\x29\x2A\x2B\x2C\x2D\x2E\x2F"
        "\x30\x31\x32\x33\x34\x35\x36\x37\x38\x39\x3A\x3B\x3C\x3D\x3E\x3F"
        "\x40\x41\x42\x43\x44\x45\x46\x47\x48\x49\x4A\x4B\x4C\x4D\x4E\x4F"
        "\x50\x51\x52\x53\x54\x55\x56\x57\x58\x59\x5A\x5B\x5C\x5D\x5E\x5F"
        "\x60\x61\x62\x63\x64\x65\x66\x67\x68\x69\x6A\x6B\x6C\x6D\x6E\x6F"
        "\x70\x71\x72\x73\x74\x75\x76\x77\x78\x79\x7A\x7B\x7C\x7D\x7E\x7F"
        "\x80\x81\x82\x83\x84\x85\x86\x87\x88\x89\x8A\x8B\x8C\x8D\x8E\x8F"
        "\x90\x91\x92\x93\x94\x95\x96\x97\x98\x99\x9A\x9B\x9C\x9D\x9E\x9F"
        "\xA0\xA1\xA2\xA3\xA4\xA5\xA6\xA7\xA8\xA9\xAA\xAB\xAC\xAD\xAE\xAF"
        "\xB0\xB1\xB2\xB3\xB4\xB5\xB6\xB7\xB8\xB9\xBA\xBB\xBC\xBD\xBE\xBF"
        "\xC0\xC1\xC2\xC3\xC4\xC5\xC6\xC7\xC8\xC9\xCA\xCB\xCC\xCD\xCE\xCF"
        "\xD0\xD1\xD2\xD3\xD4\xD5\xD6\xD7\xD8\xD9\xDA\xDB\xDC\xDD\xDE\xDF"
        "\xE0\xE1\xE2\xE3\xE4\xE5\xE6\xE7\xE8\xE9\xEA\xEB\xEC\xED\xEE\xEF"
        "\xF0\xF1\xF2\xF3\xF4\xF5\xF6\xF7\xF8\xF9\xFA\xFB\xFC\xFD\xFE"
        "\xFF", 256, "Bytes 1 to 255" },
    {
        "\x00\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0A\x0B\x0C\x0D\x0E\x0F"
        "\x10\x11\x12\x13\x14\x15\x16\x17\x18\x19\x1A\x1B\x1C\x1D\x1E\x1F"
        "\x20\x21\x22\x23\x24\x25\x26\x27\x28\x29\x2A\x2B\x2C\x2D\x2E\x2F"
        "\x30\x31\x32\x33\x34\x35\x36\x37\x38\x39\x3A\x3B\x3C\x3D\x3E\x3F"
        "\x40\x41\x42\x43\x44\x45\x46\x47\x48\x49\x4A\x4B\x4C\x4D\x4E\x4F"
        "\x50\x51\x52\x53\x54\x55\x56\x57\x58\x59\x5A\x5B\x5C\x5D\x5E\x5F"
        "\x60\x61\x62\x63\x64\x65\x66\x67\x68\x69\x6A\x6B\x6C\x6D\x6E\x6F"
        "\x70\x71\x72\x73\x74\x75\x76\x77\x78\x79\x7A\x7B\x7C\x7D\x7E\x7F"
        "\x80\x81\x82\x83\x84\x85\x86\x87\x88\x89\x8A\x8B\x8C\x8D\x8E\x8F"
        "\x90\x91\x92\x93\x94\x95\x96\x97\x98\x99\x9A\x9B\x9C\x9D\x9E\x9F"
        "\xA0\xA1\xA2\xA3\xA4\xA5\xA6\xA7\xA8\xA9\xAA\xAB\xAC\xAD\xAE\xAF"
        "\xB0\xB1\xB2\xB3\xB4\xB5\xB6\xB7\xB8\xB9\xBA\xBB\xBC\xBD\xBE\xBF"
        "\xC0\xC1\xC2\xC3\xC4\xC5\xC6\xC7\xC8\xC9\xCA\xCB\xCC\xCD\xCE\xCF"
        "\xD0\xD1\xD2\xD3\xD4\xD5\xD6\xD7\xD8\xD9\xDA\xDB\xDC\xDD\xDE\xDF"
        "\xE0\xE1\xE2\xE3\xE4\xE5\xE6\xE7\xE8\xE9\xEA\xEB\xEC\xED\xEE\xEF"
        "\xF0\xF1\xF2\xF3\xF4\xF5\xF6\xF7\xF8\xF9\xFA\xFB\xFC\xFD\xFE\xFF", 256,
        "\x01"
        "\xFF"
        "\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0A\x0B\x0C\x0D\x0E\x0F"
        "\x10\x11\x12\x13\x14\x15\x16\x17\x18\x19\x1A\x1B\x1C\x1D\x1E\x1F"
        "\x20\x21\x22\x23\x24\x25\x26\x27\x28\x29\x2A\x2B\x2C\x2D\x2E\x2F"
        "\x30\x31\x32\x33\x34\x35\x36\x37\x38\x39\x3A\x3B\x3C\x3D\x3E\x3F"
        "\x40\x41\x42\x43\x44\x45\x46\x47\x48\x49\x4A\x4B\x4C\x4D\x4E\x4F"
        "\x50\x51\x52\x53\x54\x55\x56\x57\x58\x59\x5A\x5B\x5C\x5D\x5E\x5F"
        "\x60\x61\x62\x63\x64\x65\x66\x67\x68\x69\x6A\x6B\x6C\x6D\x6E\x6F"
        "\x70\x71\x72\x73\x74\x75\x76\x77\x78\x79\x7A\x7B\x7C\x7D\x7E\x7F"
        "\x80\x81\x82\x83\x84\x85\x86\x87\x88\x89\x8A\x8B\x8C\x8D\x8E\x8F"
        "\x90\x91\x92\x93\x94\x95\x96\x97\x98\x99\x9A\x9B\x9C\x9D\x9E\x9F"
        "\xA0\xA1\xA2\xA3\xA4\xA5\xA6\xA7\xA8\xA9\xAA\xAB\xAC\xAD\xAE\xAF"
        "\xB0\xB1\xB2\xB3\xB4\xB5\xB6\xB7\xB8\xB9\xBA\xBB\xBC\xBD\xBE\xBF"
        "\xC0\xC1\xC2\xC3\xC4\xC5\xC6\xC7\xC8\xC9\xCA\xCB\xCC\xCD\xCE\xCF"
        "\xD0\xD1\xD2\xD3\xD4\xD5\xD6\xD7\xD8\xD9\xDA\xDB\xDC\xDD\xDE\xDF"
        "\xE0\xE1\xE2\xE3\xE4\xE5\xE6\xE7\xE8\xE9\xEA\xEB\xEC\xED\xEE\xEF"
        "\xF0\xF1\xF2\xF3\xF4\xF5\xF6\xF7\xF8\xF9\xFA\xFB\xFC\xFD\xFE"
        "\xFF", 257, "Bytes 0 to 255" },
    {
        "\x02\x03\x04\x05\x06\x07\x08\x09\x0A\x0B\x0C\x0D\x0E\x0F"
        "\x10\x11\x12\x13\x14\x15\x16\x17\x18\x19\x1A\x1B\x1C\x1D\x1E\x1F"
        "\x20\x21\x22\x23\x24\x25\x26\x27\x28\x29\x2A\x2B\x2C\x2D\x2E\x2F"
        "\x30\x31\x32\x33\x34\x35\x36\x37\x38\x39\x3A\x3B\x3C\x3D\x3E\x3F"
        "\x40\x41\x42\x43\x44\x45\x46\x47\x48\x49\x4A\x4B\x4C\x4D\x4E\x4F"
        "\x50\x51\x52\x53\x54\x55\x56\x57\x58\x59\x5A\x5B\x5C\x5D\x5E\x5F"
        "\x60\x61\x62\x63\x64\x65\x66\x67\x68\x69\x6A\x6B\x6C\x6D\x6E\x6F"
        "\x70\x71\x72\x73\x74\x75\x76\x77\x78\x79\x7A\x7B\x7C\x7D\x7E\x7F"
        "\x80\x81\x82\x83\x84\x85\x86\x87\x88\x89\x8A\x8B\x8C\x8D\x8E\x8F"
        "\x90\x91\x92\x93\x94\x95\x96\x97\x98\x99\x9A\x9B\x9C\x9D\x9E\x9F"
        "\xA0\xA1\xA2\xA3\xA4\xA5\xA6\xA7\xA8\xA9\xAA\xAB\xAC\xAD\xAE\xAF"
        "\xB0\xB1\xB2\xB3\xB4\xB5\xB6\xB7\xB8\xB9\xBA\xBB\xBC\xBD\xBE\xBF"
        "\xC0\xC1\xC2\xC3\xC4\xC5\xC6\xC7\xC8\xC9\xCA\xCB\xCC\xCD\xCE\xCF"
        "\xD0\xD1\xD2\xD3\xD4\xD5\xD6\xD7\xD8\xD9\xDA\xDB\xDC\xDD\xDE\xDF"
        "\xE0\xE1\xE2\xE3\xE4\xE5\xE6\xE7\xE8\xE9\xEA\xEB\xEC\xED\xEE\xEF"
        "\xF0\xF1\xF2\xF3\xF4\xF5\xF6\xF7\xF8\xF9\xFA\xFB\xFC\xFD\xFE\xFF", 254,
        "\xFF"
        "\x02\x03\x04\x05\x06\x07\x08\x09\x0A\x0B\x0C\x0D\x0E\x0F"
        "\x10\x11\x12\x13\x14\x15\x16\x17\x18\x19\x1A\x1B\x1C\x1D\x1E\x1F"
        "\x20\x21\x22\x23\x24\x25\x26\x27\x28\x29\x2A\x2B\x2C\x2D\x2E\x2F"
        "\x30\x31\x32\x33\x34\x35\x36\x37\x38\x39\x3A\x3B\x3C\x3D\x3E\x3F"
        "\x40\x41\x42\x43\x44\x45\x46\x47\x48\x49\x4A\x4B\x4C\x4D\x4E\x4F"
        "\x50\x51\x52\x53\x54\x55\x56\x57\x58\x59\x5A\x5B\x5C\x5D\x5E\x5F"
        "\x60\x61\x62\x63\x64\x65\x66\x67\x68\x69\x6A\x6B\x6C\x6D\x6E\x6F"
        "\x70\x71\x72\x73\x74\x75\x76\x77\x78\x79\x7A\x7B\x7C\x7D\x7E\x7F"
        "\x80\x81\x82\x83\x84\x85\x86\x87\x88\x89\x8A\x8B\x8C\x8D\x8E\x8F"
        "\x90\x91\x92\x93\x94\x95\x96\x97\x98\x99\x9A\x9B\x9C\x9D\x9E\x9F"
        "\xA0\xA1\xA2\xA3\xA4\xA5\xA6\xA7\xA8\xA9\xAA\xAB\xAC\xAD\xAE\xAF"
        "\xB0\xB1\xB2\xB3\xB4\xB5\xB6\xB7\xB8\xB9\xBA\xBB\xBC\xBD\xBE\xBF"
        "\xC0\xC1\xC2\xC3\xC4\xC5\xC6\xC7\xC8\xC9\xCA\xCB\xCC\xCD\xCE\xCF"
        "\xD0\xD1\xD2\xD3\xD4\xD5\xD6\xD7\xD8\xD9\xDA\xDB\xDC\xDD\xDE\xDF"
        "\xE0\xE1\xE2\xE3\xE4\xE5\xE6\xE7\xE8\xE9\xEA\xEB\xEC\xED\xEE\xEF"
        "\xF0\xF1\xF2\xF3\xF4\xF5\xF6\xF7\xF8\xF9\xFA\xFB\xFC\xFD\xFE", 254, "Bytes 2 to 255" },
};

typedef struct
{
    const uint8_t *     encoded_ptr;
    size_t              encoded_len;
    cobsr_decode_status status;
    const char *        description_ptr;
} decode_error_info;

static const decode_error_info cobsr_decode_error_tests[] =
{
    { "\x00", 1,
        COBSR_DECODE_ZERO_BYTE_IN_INPUT, "Zero length code" },
    { "\x05""1234\x00", 6,
        COBSR_DECODE_ZERO_BYTE_IN_INPUT, "Zero length code at end" },
    { "\x05""12\x00""4", 5,
        COBSR_DECODE_ZERO_BYTE_IN_INPUT, "Zero byte in data" },
};

/* Extra space after the end of a buffer, to detect writes past the end */
#define GUARD_LEN           (100u)
#define GUARD_BYTE          (0xAAu)

/* Big enough for any test case, including the guard space */
#define TEST_CASE_BUF_LEN   (400u)

/*****************************************************************************
 * Helper Functions
 ****************************************************************************/

static void print_hex(const uint8_t * src_ptr, size_t src_len)
{
    size_t              i;


    for (i = 0; i < src_len; i++)
    {
        printf("%02X ", *src_ptr++);
    }
}

static uint8_t non_zero_byte_next(uint8_t non_zero_byte)
{
    if (non_zero_byte >= 'A' && non_zero_byte < 'Z')
    {
        ++non_zero_byte;
    }
    else if (non_zero_byte == 'Z')
    {
        non_zero_byte = 'a';
    }
    if (non_zero_byte >= 'a' && non_zero_byte < 'z')
    {
        ++non_zero_byte;
    }
    else if (non_zero_byte == 'z')
    {
        non_zero_byte = '0';
    }
    else if (non_zero_byte >= '0' && non_zero_byte < '9')
    {
        ++non_zero_byte;
    }
    else if (non_zero_byte == '9')
    {
        non_zero_byte = 'A';
    }
    else
    {
        non_zero_byte = 'A';
    }
    return non_zero_byte;
}

static uint8_t non_zero_byte_fill(void * p_dst, uint8_t start_value, size_t len)
{
    uint8_t * p_dst_u8 = p_dst;
    uint8_t non_zero_byte = start_value ? start_value : 'A';
    while (len--)
    {
        *p_dst_u8++ = non_zero_byte;
        non_zero_byte = non_zero_byte_next(non_zero_byte);
    }
    return non_zero_byte;
}

/* Compare bytes, allowing a length of zero (which Unity's array asserts reject). */
static void assert_bytes_equal(const uint8_t * expected_ptr, const uint8_t * actual_ptr, size_t len, const char * msg)
{
    if (len)
    {
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(expected_ptr, actual_ptr, len, msg);
    }
}

static void assert_guard_intact(const uint8_t * buf_ptr, size_t start, size_t end, const char * msg)
{
    if (start < end)
    {
        TEST_ASSERT_EACH_EQUAL_UINT8_MESSAGE(GUARD_BYTE, &buf_ptr[start], end - start, msg);
    }
}

/* Simple pseudo-random generator (xorshift32), so that test data is the same on every platform. */
static uint32_t random_next(uint32_t * p_state)
{
    uint32_t x = *p_state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *p_state = x;
    return x;
}

/*****************************************************************************
 * Test Functions
 ****************************************************************************/

void test_COBSR_ENCODE_DST_BUF_LEN_MAX(void)
{
    TEST_ASSERT_EQUAL_size_t(1, COBSR_ENCODE_DST_BUF_LEN_MAX(0));
    TEST_ASSERT_EQUAL_size_t(2, COBSR_ENCODE_DST_BUF_LEN_MAX(1));
    TEST_ASSERT_EQUAL_size_t(3, COBSR_ENCODE_DST_BUF_LEN_MAX(2));

    TEST_ASSERT_EQUAL_size_t(254, COBSR_ENCODE_DST_BUF_LEN_MAX(253));
    TEST_ASSERT_EQUAL_size_t(255, COBSR_ENCODE_DST_BUF_LEN_MAX(254));
    TEST_ASSERT_EQUAL_size_t(257, COBSR_ENCODE_DST_BUF_LEN_MAX(255));
    TEST_ASSERT_EQUAL_size_t(258, COBSR_ENCODE_DST_BUF_LEN_MAX(256));

    TEST_ASSERT_EQUAL_size_t(509, COBSR_ENCODE_DST_BUF_LEN_MAX(507));
    TEST_ASSERT_EQUAL_size_t(510, COBSR_ENCODE_DST_BUF_LEN_MAX(508));
    TEST_ASSERT_EQUAL_size_t(512, COBSR_ENCODE_DST_BUF_LEN_MAX(509));
    TEST_ASSERT_EQUAL_size_t(513, COBSR_ENCODE_DST_BUF_LEN_MAX(510));
}

void test_cobsr_fixed(void)
{
    uint8_t             encode_out[COBSR_ENCODE_DST_BUF_LEN_MAX(1000)];
    uint8_t             decode_out[1000];
    cobsr_encode_result encode_result;
    cobsr_decode_result decode_result;
    size_t              i;


    for (i = 0; i < dimof(cobsr_tests); i++)
    {
        memset(encode_out, 'A', sizeof(encode_out));

        encode_result = cobsr_encode(encode_out, sizeof(encode_out), cobsr_tests[i].data_ptr, cobsr_tests[i].data_len);
        TEST_ASSERT_EQUAL_MESSAGE(COBSR_ENCODE_OK, encode_result.status, cobsr_tests[i].description_ptr);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(cobsr_tests[i].encoded_len, encode_result.out_len, cobsr_tests[i].description_ptr);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(cobsr_tests[i].encoded_ptr, encode_out, cobsr_tests[i].encoded_len, cobsr_tests[i].description_ptr);

        decode_result = cobsr_decode(decode_out, sizeof(decode_out), encode_out, encode_result.out_len);
        TEST_ASSERT_EQUAL_MESSAGE(COBSR_DECODE_OK, decode_result.status, cobsr_tests[i].description_ptr);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(cobsr_tests[i].data_len, decode_result.out_len, cobsr_tests[i].description_ptr);
        if (cobsr_tests[i].data_len)
        {
            TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(cobsr_tests[i].data_ptr, decode_out, cobsr_tests[i].data_len, cobsr_tests[i].description_ptr);
        }
    }
}

void test_cobsr_fixed_encode_out_buffer_overflow(void)
{
    uint8_t             encode_out[COBSR_ENCODE_DST_BUF_LEN_MAX(1000)];
    size_t              encode_out_len;
    cobsr_encode_result encode_result;
    size_t              i;


    for (i = 0; i < dimof(cobsr_tests); i++)
    {
        memset(encode_out, 'A', sizeof(encode_out));

        // Output buffer is the size of the maximum encoded length. Encoding should always succeed.
        encode_out_len = COBSR_ENCODE_DST_BUF_LEN_MAX(cobsr_tests[i].data_len);
        encode_result = cobsr_encode(encode_out, encode_out_len, cobsr_tests[i].data_ptr, cobsr_tests[i].data_len);
        TEST_ASSERT_EQUAL_MESSAGE(COBSR_ENCODE_OK, encode_result.status, cobsr_tests[i].description_ptr);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(cobsr_tests[i].encoded_len, encode_result.out_len, cobsr_tests[i].description_ptr);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(cobsr_tests[i].encoded_ptr, encode_out, cobsr_tests[i].encoded_len, cobsr_tests[i].description_ptr);

        memset(encode_out, 'A', sizeof(encode_out));

        // Output buffer is just one smaller than the encoded length. It should always overflow.
        encode_out_len = cobsr_tests[i].encoded_len - 1u;
        encode_result = cobsr_encode(encode_out, encode_out_len, cobsr_tests[i].data_ptr, cobsr_tests[i].data_len);
        TEST_ASSERT_EQUAL(COBSR_ENCODE_OUT_BUFFER_OVERFLOW, encode_result.status);
    }
}

void test_cobsr_fixed_decode_out_buffer_overflow(void)
{
    uint8_t              decode_out[COBSR_DECODE_DST_BUF_LEN_MAX(1000)];
    size_t               decode_out_len;
    cobsr_decode_result  decode_result;
    size_t               i;


    for (i = 0; i < dimof(cobsr_tests); i++)
    {
        memset(decode_out, 'A', sizeof(decode_out));

        // Output buffer is the size of the maximum decoded length. Decoding should always succeed.
        decode_out_len = COBSR_DECODE_DST_BUF_LEN_MAX(cobsr_tests[i].encoded_len);
        decode_result = cobsr_decode(decode_out, decode_out_len, cobsr_tests[i].encoded_ptr, cobsr_tests[i].encoded_len);
        TEST_ASSERT_EQUAL_MESSAGE(COBSR_DECODE_OK, decode_result.status, cobsr_tests[i].description_ptr);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(cobsr_tests[i].data_len, decode_result.out_len, cobsr_tests[i].description_ptr);
        if (cobsr_tests[i].data_len)
        {
            TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(cobsr_tests[i].data_ptr, decode_out, cobsr_tests[i].data_len, cobsr_tests[i].description_ptr);
        }

        memset(decode_out, 'A', sizeof(decode_out));

        if (cobsr_tests[i].data_len)
        {
            // Output buffer is just one smaller than the decoded length. It should always overflow.
            decode_out_len = cobsr_tests[i].data_len - 1u;
            decode_result = cobsr_decode(decode_out, decode_out_len, cobsr_tests[i].encoded_ptr, cobsr_tests[i].encoded_len);
            TEST_ASSERT_EQUAL_MESSAGE(COBSR_DECODE_OUT_BUFFER_OVERFLOW, decode_result.status, cobsr_tests[i].description_ptr);
        }
    }
}

void test_cobsr_zeros(void)
{
    uint8_t             data[530];
    uint8_t             expected_encode[COBSR_ENCODE_DST_BUF_LEN_MAX(530)];
    size_t              expected_encode_len;
    uint8_t             encode_out[COBSR_ENCODE_DST_BUF_LEN_MAX(530)];
    uint8_t             decode_out[530];
    char                msg[100];
    cobsr_encode_result encode_result;
    cobsr_decode_result decode_result;
    size_t              i;

    memset(data, 0u, sizeof(data));
    memset(expected_encode, 0x01u, sizeof(expected_encode));

    for (i = 1u; i < dimof(data); i++)
    {
        snprintf(msg, sizeof(msg), "i = %zu", i);
        expected_encode_len = i + 1u;
        encode_result = cobsr_encode(encode_out, sizeof(encode_out), data, i);
        TEST_ASSERT_EQUAL_MESSAGE(COBSR_ENCODE_OK, encode_result.status, msg);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(expected_encode_len, encode_result.out_len, msg);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(expected_encode, encode_out, encode_result.out_len, msg);

        decode_result = cobsr_decode(decode_out, sizeof(decode_out), encode_out, encode_result.out_len);
        TEST_ASSERT_EQUAL_MESSAGE(COBSR_DECODE_OK, decode_result.status, msg);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(i, decode_result.out_len, msg);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(data, decode_out, i, msg);
    }
}

void test_cobsr_255(void)
{
    uint8_t             data[530];
    uint8_t             expected_encode[COBSR_ENCODE_DST_BUF_LEN_MAX(530)];
    size_t              expected_encode_len;
    uint8_t             encode_out[COBSR_ENCODE_DST_BUF_LEN_MAX(530)];
    uint8_t             decode_out[530];
    char                msg[100];
    cobsr_encode_result encode_result;
    cobsr_decode_result decode_result;
    size_t              i;

    memset(data, 0xFFu, sizeof(data));
    memset(expected_encode, 0xFFu, sizeof(expected_encode));

    for (i = 1u; i < dimof(data); i++)
    {
        snprintf(msg, sizeof(msg), "i = %zu", i);
        expected_encode_len = i + ((i - 1u) / 254u);
        encode_result = cobsr_encode(encode_out, sizeof(encode_out), data, i);
        TEST_ASSERT_EQUAL_MESSAGE(COBSR_ENCODE_OK, encode_result.status, msg);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(expected_encode_len, encode_result.out_len, msg);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(expected_encode, encode_out, encode_result.out_len, msg);

        decode_result = cobsr_decode(decode_out, sizeof(decode_out), encode_out, encode_result.out_len);
        TEST_ASSERT_EQUAL_MESSAGE(COBSR_DECODE_OK, decode_result.status, msg);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(i, decode_result.out_len, msg);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(data, decode_out, i, msg);
    }
}

void test_cobsr_nonzeros(void)
{
    uint8_t *           p_dst;
    uint8_t             data[1000];
    uint8_t             expected_encode[COBSR_ENCODE_DST_BUF_LEN_MAX(1000)];
    size_t              expected_encode_len;
    uint8_t             encode_out[COBSR_ENCODE_DST_BUF_LEN_MAX(1000)];
    uint8_t             decode_out[1000];
    char                msg[100];
    cobsr_encode_result encode_result;
    cobsr_decode_result decode_result;
    size_t              i;
    size_t              chunk_len;
    size_t              j;
    uint8_t             non_zero_byte;

    non_zero_byte_fill(data, 'A', sizeof(data));
    for (i = 1u; i < dimof(data); i++)
    {
        snprintf(msg, sizeof(msg), "i = %zu", i);
        p_dst = expected_encode;
        expected_encode_len = 0;
        non_zero_byte = 'A';
        for (j = 0, chunk_len = 0;
            j < i;
            j += chunk_len)
        {
            chunk_len = MIN(254, i - j);
            *p_dst++ = (uint8_t)(chunk_len + 1u);
            non_zero_byte = non_zero_byte_fill(p_dst, non_zero_byte, chunk_len);
            p_dst += chunk_len;
            expected_encode_len += chunk_len + 1u;
        }
        if (expected_encode[expected_encode_len - 1u] >= chunk_len + 1u)
        {
            expected_encode[expected_encode_len - chunk_len - 1u] = expected_encode[expected_encode_len - 1u];
            expected_encode_len--;
        }

        encode_result = cobsr_encode(encode_out, sizeof(encode_out), data, i);
        TEST_ASSERT_EQUAL_MESSAGE(COBSR_ENCODE_OK, encode_result.status, msg);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(expected_encode_len, encode_result.out_len, msg);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(expected_encode, encode_out, encode_result.out_len, msg);

        decode_result = cobsr_decode(decode_out, sizeof(decode_out), encode_out, encode_result.out_len);
        TEST_ASSERT_EQUAL_MESSAGE(COBSR_DECODE_OK, decode_result.status, msg);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(i, decode_result.out_len, msg);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(data, decode_out, i, msg);
    }
}

void test_cobsr_in_place(void)
{
    uint8_t             data[510];
    uint8_t             buffer[COBSR_ENCODE_DST_BUF_LEN_MAX(510)];
    uint8_t             expected[COBSR_ENCODE_DST_BUF_LEN_MAX(510)];
    cobsr_encode_result encode_result;
    cobsr_encode_result expected_result;
    cobsr_decode_result decode_result;
    size_t              i;
    size_t              j;
    size_t              src_offset;

    for (j = 0u; j < sizeof(data); j++)
    {
        data[j] = ((j % 29u) == 0u) ? 0u : (uint8_t)((j % 251u) + 1u);
    }

    for (i = 0u; i <= sizeof(data); i++)
    {
        src_offset = COBSR_ENCODE_SRC_OFFSET(i);
        memcpy(buffer + src_offset, data, i);

        expected_result = cobsr_encode(expected, sizeof(expected), data, i);
        encode_result = cobsr_encode(buffer, sizeof(buffer), buffer + src_offset, i);

        TEST_ASSERT_EQUAL(COBSR_ENCODE_OK, encode_result.status);
        TEST_ASSERT_EQUAL_size_t(expected_result.out_len, encode_result.out_len);
        TEST_ASSERT_EQUAL_UINT8_ARRAY(expected, buffer, encode_result.out_len);

        decode_result = cobsr_decode(buffer, sizeof(buffer), buffer, encode_result.out_len);

        TEST_ASSERT_EQUAL(COBSR_DECODE_OK, decode_result.status);
        TEST_ASSERT_EQUAL_size_t(i, decode_result.out_len);
        if (i != 0u)
        {
            TEST_ASSERT_EQUAL_UINT8_ARRAY(data, buffer, i);
        }
    }
}

/* Encode with every output buffer size, from 0 to larger than needed. */
void test_cobsr_encode_all_out_buffer_sizes(void)
{
    uint8_t             encode_out[TEST_CASE_BUF_LEN];
    uint8_t             decode_out[TEST_CASE_BUF_LEN];
    char                msg[100];
    cobsr_encode_result encode_result;
    cobsr_decode_result decode_result;
    size_t              buf_len_max;
    size_t              buf_len;
    size_t              i;

    for (i = 0; i < dimof(cobsr_tests); i++)
    {
        buf_len_max = COBSR_ENCODE_DST_BUF_LEN_MAX(cobsr_tests[i].data_len) + GUARD_LEN;
        TEST_ASSERT_TRUE(buf_len_max <= sizeof(encode_out));

        for (buf_len = 0; buf_len <= buf_len_max; buf_len++)
        {
            snprintf(msg, sizeof(msg), "%s, buf_len = %zu", cobsr_tests[i].description_ptr, buf_len);
            memset(encode_out, GUARD_BYTE, sizeof(encode_out));

            encode_result = cobsr_encode(encode_out, buf_len, cobsr_tests[i].data_ptr, cobsr_tests[i].data_len);

            /* Must never write past the end of the buffer */
            TEST_ASSERT_TRUE_MESSAGE(encode_result.out_len <= buf_len, msg);
            assert_guard_intact(encode_out, buf_len, sizeof(encode_out), msg);

            /* The final byte may be written to the buffer before being moved to the
             * length code, so encoding may need 1 byte more than the encoded length. */
            if (buf_len < cobsr_tests[i].encoded_len)
            {
                TEST_ASSERT_EQUAL_MESSAGE(COBSR_ENCODE_OUT_BUFFER_OVERFLOW, encode_result.status, msg);
            }
            else if (buf_len > cobsr_tests[i].encoded_len || buf_len >= COBSR_ENCODE_DST_BUF_LEN_MAX(cobsr_tests[i].data_len))
            {
                TEST_ASSERT_EQUAL_MESSAGE(COBSR_ENCODE_OK, encode_result.status, msg);
            }

            if (encode_result.status == COBSR_ENCODE_OK)
            {
                TEST_ASSERT_EQUAL_size_t_MESSAGE(cobsr_tests[i].encoded_len, encode_result.out_len, msg);
                assert_bytes_equal(cobsr_tests[i].encoded_ptr, encode_out, cobsr_tests[i].encoded_len, msg);
            }
            else
            {
                /* Truncated output should decode to the start of the data */
                TEST_ASSERT_EQUAL_MESSAGE(COBSR_ENCODE_OUT_BUFFER_OVERFLOW, encode_result.status, msg);
                decode_result = cobsr_decode(decode_out, sizeof(decode_out), encode_out, encode_result.out_len);
                TEST_ASSERT_EQUAL_MESSAGE(COBSR_DECODE_OK, decode_result.status, msg);
                TEST_ASSERT_TRUE_MESSAGE(decode_result.out_len <= cobsr_tests[i].data_len, msg);
                assert_bytes_equal(cobsr_tests[i].data_ptr, decode_out, decode_result.out_len, msg);
            }
        }
    }
}

/* Decode with every output buffer size, from 0 to larger than needed. */
void test_cobsr_decode_all_out_buffer_sizes(void)
{
    uint8_t             decode_out[TEST_CASE_BUF_LEN];
    char                msg[100];
    cobsr_decode_result decode_result;
    size_t              buf_len_max;
    size_t              buf_len;
    size_t              i;

    for (i = 0; i < dimof(cobsr_tests); i++)
    {
        buf_len_max = COBSR_DECODE_DST_BUF_LEN_MAX(cobsr_tests[i].encoded_len) + GUARD_LEN;
        TEST_ASSERT_TRUE(buf_len_max <= sizeof(decode_out));

        for (buf_len = 0; buf_len <= buf_len_max; buf_len++)
        {
            snprintf(msg, sizeof(msg), "%s, buf_len = %zu", cobsr_tests[i].description_ptr, buf_len);
            memset(decode_out, GUARD_BYTE, sizeof(decode_out));

            decode_result = cobsr_decode(decode_out, buf_len, cobsr_tests[i].encoded_ptr, cobsr_tests[i].encoded_len);

            if (buf_len < cobsr_tests[i].data_len)
            {
                /* Output should be the start of the data, filling the buffer */
                TEST_ASSERT_EQUAL_MESSAGE(COBSR_DECODE_OUT_BUFFER_OVERFLOW, decode_result.status, msg);
                TEST_ASSERT_EQUAL_size_t_MESSAGE(buf_len, decode_result.out_len, msg);
            }
            else
            {
                TEST_ASSERT_EQUAL_MESSAGE(COBSR_DECODE_OK, decode_result.status, msg);
                TEST_ASSERT_EQUAL_size_t_MESSAGE(cobsr_tests[i].data_len, decode_result.out_len, msg);
            }
            assert_bytes_equal(cobsr_tests[i].data_ptr, decode_out, decode_result.out_len, msg);

            /* Must never write past the end of the output */
            assert_guard_intact(decode_out, decode_result.out_len, sizeof(decode_out), msg);
        }
    }
}

/* Decode with the output overwriting the input. */
void test_cobsr_decode_in_place(void)
{
    uint8_t             buf[TEST_CASE_BUF_LEN];
    cobsr_decode_result decode_result;
    size_t              i;

    for (i = 0; i < dimof(cobsr_tests); i++)
    {
        memset(buf, GUARD_BYTE, sizeof(buf));
        memcpy(buf, cobsr_tests[i].encoded_ptr, cobsr_tests[i].encoded_len);

        decode_result = cobsr_decode(buf, cobsr_tests[i].encoded_len, buf, cobsr_tests[i].encoded_len);
        TEST_ASSERT_EQUAL_MESSAGE(COBSR_DECODE_OK, decode_result.status, cobsr_tests[i].description_ptr);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(cobsr_tests[i].data_len, decode_result.out_len, cobsr_tests[i].description_ptr);
        assert_bytes_equal(cobsr_tests[i].data_ptr, buf, cobsr_tests[i].data_len, cobsr_tests[i].description_ptr);
        assert_guard_intact(buf, cobsr_tests[i].encoded_len, sizeof(buf), cobsr_tests[i].description_ptr);
    }
}

void test_cobsr_decode_errors(void)
{
    uint8_t             decode_out[100];
    cobsr_decode_result decode_result;
    size_t              i;

    for (i = 0; i < dimof(cobsr_decode_error_tests); i++)
    {
        decode_result = cobsr_decode(decode_out, sizeof(decode_out),
                                     cobsr_decode_error_tests[i].encoded_ptr, cobsr_decode_error_tests[i].encoded_len);
        TEST_ASSERT_EQUAL_MESSAGE(cobsr_decode_error_tests[i].status, decode_result.status, cobsr_decode_error_tests[i].description_ptr);
    }
}

/* Non-zero bytes followed by a single zero byte. The zero means there is no
 * final data byte to move, so the encoding is the same as plain COBS. */
void test_cobsr_nonzeros_trailing_zero(void)
{
    uint8_t *           p_dst;
    uint8_t             data[1000];
    uint8_t             expected_encode[COBSR_ENCODE_DST_BUF_LEN_MAX(1000)];
    size_t              expected_encode_len;
    uint8_t             encode_out[COBSR_ENCODE_DST_BUF_LEN_MAX(1000)];
    uint8_t             decode_out[1000];
    char                msg[100];
    cobsr_encode_result encode_result;
    cobsr_decode_result decode_result;
    size_t              i;
    size_t              chunk_len;
    size_t              j;

    for (i = 1u; i < dimof(data); i++)
    {
        snprintf(msg, sizeof(msg), "i = %zu", i);
        non_zero_byte_fill(data, 'A', i);
        data[i] = 0u;

        p_dst = expected_encode;
        for (j = 0, chunk_len = 0;
            j < i;
            j += chunk_len)
        {
            chunk_len = MIN(254, i - j);
            *p_dst++ = (uint8_t)(chunk_len + 1u);
            memcpy(p_dst, &data[j], chunk_len);
            p_dst += chunk_len;
        }
        if (chunk_len == 254u)
        {
            /* A full chunk has no implied zero, so the zero needs its own length code */
            *p_dst++ = 0x01u;
        }
        *p_dst++ = 0x01u;
        expected_encode_len = (size_t)(p_dst - expected_encode);

        encode_result = cobsr_encode(encode_out, sizeof(encode_out), data, i + 1u);
        TEST_ASSERT_EQUAL_MESSAGE(COBSR_ENCODE_OK, encode_result.status, msg);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(expected_encode_len, encode_result.out_len, msg);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(expected_encode, encode_out, encode_result.out_len, msg);

        decode_result = cobsr_decode(decode_out, sizeof(decode_out), encode_out, encode_result.out_len);
        TEST_ASSERT_EQUAL_MESSAGE(COBSR_DECODE_OK, decode_result.status, msg);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(i + 1u, decode_result.out_len, msg);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(data, decode_out, i + 1u, msg);
    }
}

void test_cobsr_random(void)
{
    uint8_t             data[2000];
    uint8_t             encode_out[COBSR_ENCODE_DST_BUF_LEN_MAX(2000)];
    uint8_t             decode_out[2000];
    char                msg[100];
    cobsr_encode_result encode_result;
    cobsr_decode_result decode_result;
    uint32_t            random_state = 1u;
    size_t              data_len;
    size_t              i;
    size_t              j;

    for (i = 0; i < 5000u; i++)
    {
        data_len = random_next(&random_state) % (sizeof(data) + 1u);
        for (j = 0; j < data_len; j++)
        {
            data[j] = (uint8_t)(random_next(&random_state) >> 24);
        }
        snprintf(msg, sizeof(msg), "i = %zu, data_len = %zu", i, data_len);

        encode_result = cobsr_encode(encode_out, sizeof(encode_out), data, data_len);
        TEST_ASSERT_EQUAL_MESSAGE(COBSR_ENCODE_OK, encode_result.status, msg);
        TEST_ASSERT_TRUE_MESSAGE(encode_result.out_len <= COBSR_ENCODE_DST_BUF_LEN_MAX(data_len), msg);
        TEST_ASSERT_NULL_MESSAGE(memchr(encode_out, 0, encode_result.out_len), msg);

        decode_result = cobsr_decode(decode_out, sizeof(decode_out), encode_out, encode_result.out_len);
        TEST_ASSERT_EQUAL_MESSAGE(COBSR_DECODE_OK, decode_result.status, msg);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(data_len, decode_result.out_len, msg);
        assert_bytes_equal(data, decode_out, data_len, msg);
    }
}

/**
 * \brief Common set up code for each unit test
 */
void setUp( void )
{
}

/**
 * \brief Common take-down code for the end of each unit test
 */
void tearDown( void )
{
}

static void test_cobsr_null_pointers(void)
{
    uint8_t buffer[4] = { 1u, 0u, 0u, 0u };
    size_t len;
    cobsr_encode_result encoded;
    cobsr_decode_result decoded;

    for (len = 0u; len <= 1u; len++)
    {
        encoded = cobsr_encode(buffer, sizeof(buffer), NULL, len);
        TEST_ASSERT_EQUAL(COBSR_ENCODE_NULL_POINTER, encoded.status);
        TEST_ASSERT_EQUAL_size_t(0u, encoded.out_len);
        encoded = cobsr_encode(NULL, len, buffer, 1u);
        TEST_ASSERT_EQUAL(COBSR_ENCODE_NULL_POINTER, encoded.status);
        TEST_ASSERT_EQUAL_size_t(0u, encoded.out_len);
        decoded = cobsr_decode(buffer, sizeof(buffer), NULL, len);
        TEST_ASSERT_EQUAL(COBSR_DECODE_NULL_POINTER, decoded.status);
        TEST_ASSERT_EQUAL_size_t(0u, decoded.out_len);
        decoded = cobsr_decode(NULL, len, buffer, 1u);
        TEST_ASSERT_EQUAL(COBSR_DECODE_NULL_POINTER, decoded.status);
        TEST_ASSERT_EQUAL_size_t(0u, decoded.out_len);
    }
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    UNITY_BEGIN();

    RUN_TEST(test_cobsr_null_pointers);

    RUN_TEST(test_COBSR_ENCODE_DST_BUF_LEN_MAX);
    RUN_TEST(test_cobsr_fixed);
    RUN_TEST(test_cobsr_fixed_encode_out_buffer_overflow);
    RUN_TEST(test_cobsr_fixed_decode_out_buffer_overflow);
    RUN_TEST(test_cobsr_zeros);
    RUN_TEST(test_cobsr_255);
    RUN_TEST(test_cobsr_nonzeros);
    RUN_TEST(test_cobsr_nonzeros_trailing_zero);
    RUN_TEST(test_cobsr_encode_all_out_buffer_sizes);
    RUN_TEST(test_cobsr_decode_all_out_buffer_sizes);
    RUN_TEST(test_cobsr_in_place);
    RUN_TEST(test_cobsr_decode_in_place);
    RUN_TEST(test_cobsr_decode_errors);
    RUN_TEST(test_cobsr_random);

    return UNITY_END();

    return 0;
}
