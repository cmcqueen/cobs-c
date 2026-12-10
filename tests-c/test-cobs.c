/*****************************************************************************
 *
 * \file test-cobs.c
 *
 * \brief Unit Tests for COBS
 *
 ****************************************************************************/


/*****************************************************************************
 * Includes
 ****************************************************************************/

#include "cobs.h"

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

static const data_info cobs_tests[] =
{
    { "", 0,
        "\x01", 1, "Empty" },
    { "1", 1,
        "\x02""1", 2, "1 large non-zero byte" },
    { "\x02", 1,
        "\x02\x02", 2, "1 small non-zero byte" },
    { "\x01", 1,
        "\x02\x01", 2, "1 smallest non-zero byte" },
    { "12345", 5,
        "\x06""12345", 6, "5 non-zero bytes" },
    { "12345\x00""6789", 10,
        "\x06""12345\x05""6789", 11, "Zero in middle" },
    { "\x00""12345\x00""6789", 11,
        "\x01\x06""12345\x05""6789", 12, "Zero at start and middle" },
    { "12345\x00""6789\x00", 11,
        "\x06""12345\x05""6789\x01", 12, "Zero at start and end" },
    { "\x00", 1,
        "\x01\x01", 2, "1 zero byte" },
    { "\x00\x00", 2,
        "\x01\x01\x01", 3, "2 zero bytes" },
    { "\x00\x00\x00", 3,
        "\x01\x01\x01\x01", 4, "3 zero bytes" },
};

/*****************************************************************************
 * Helper Functions
 ****************************************************************************/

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

/*****************************************************************************
 * Test Functions
 ****************************************************************************/

void test_COBS_ENCODE_DST_BUF_LEN_MAX(void)
{
    TEST_ASSERT_EQUAL_size_t(1, COBS_ENCODE_DST_BUF_LEN_MAX(0));
    TEST_ASSERT_EQUAL_size_t(2, COBS_ENCODE_DST_BUF_LEN_MAX(1));
    TEST_ASSERT_EQUAL_size_t(3, COBS_ENCODE_DST_BUF_LEN_MAX(2));

    TEST_ASSERT_EQUAL_size_t(254, COBS_ENCODE_DST_BUF_LEN_MAX(253));
    TEST_ASSERT_EQUAL_size_t(255, COBS_ENCODE_DST_BUF_LEN_MAX(254));
    TEST_ASSERT_EQUAL_size_t(257, COBS_ENCODE_DST_BUF_LEN_MAX(255));
    TEST_ASSERT_EQUAL_size_t(258, COBS_ENCODE_DST_BUF_LEN_MAX(256));

    TEST_ASSERT_EQUAL_size_t(509, COBS_ENCODE_DST_BUF_LEN_MAX(507));
    TEST_ASSERT_EQUAL_size_t(510, COBS_ENCODE_DST_BUF_LEN_MAX(508));
    TEST_ASSERT_EQUAL_size_t(512, COBS_ENCODE_DST_BUF_LEN_MAX(509));
    TEST_ASSERT_EQUAL_size_t(513, COBS_ENCODE_DST_BUF_LEN_MAX(510));
}

void test_cobs_fixed(void)
{
    uint8_t             encode_out[COBS_ENCODE_DST_BUF_LEN_MAX(1000)];
    uint8_t             decode_out[1000];
    cobs_encode_result  encode_result;
    cobs_decode_result  decode_result;
    size_t              i;


    for (i = 0; i < dimof(cobs_tests); i++)
    {
        memset(encode_out, 'A', sizeof(encode_out));

        encode_result = cobs_encode(encode_out, sizeof(encode_out), cobs_tests[i].data_ptr, cobs_tests[i].data_len);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(cobs_tests[i].encoded_len, encode_result.out_len, cobs_tests[i].description_ptr);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(cobs_tests[i].encoded_ptr, encode_out, cobs_tests[i].encoded_len, cobs_tests[i].description_ptr);

        decode_result = cobs_decode(decode_out, sizeof(decode_out), encode_out, encode_result.out_len);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(cobs_tests[i].data_len, decode_result.out_len, cobs_tests[i].description_ptr);
        if (cobs_tests[i].data_len)
        {
            TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(cobs_tests[i].data_ptr, decode_out, cobs_tests[i].data_len, cobs_tests[i].description_ptr);
        }
    }
}

void test_cobs_fixed_encode_out_buffer_overflow(void)
{
    uint8_t             encode_out[COBS_ENCODE_DST_BUF_LEN_MAX(1000)];
    size_t              encode_out_len;
    cobs_encode_result  encode_result;
    size_t              i;


    for (i = 0; i < dimof(cobs_tests); i++)
    {
        memset(encode_out, 'A', sizeof(encode_out));

        // Output buffer is the size of the maximum encoded length. Encoding should always succeed.
        encode_out_len = COBS_ENCODE_DST_BUF_LEN_MAX(cobs_tests[i].data_len);
        encode_result = cobs_encode(encode_out, encode_out_len, cobs_tests[i].data_ptr, cobs_tests[i].data_len);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(cobs_tests[i].encoded_len, encode_result.out_len, cobs_tests[i].description_ptr);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(cobs_tests[i].encoded_ptr, encode_out, cobs_tests[i].encoded_len, cobs_tests[i].description_ptr);

        memset(encode_out, 'A', sizeof(encode_out));

        // Output buffer is just one smaller than the encoded length. It should always overflow.
        encode_out_len = cobs_tests[i].encoded_len - 1u;
        encode_result = cobs_encode(encode_out, encode_out_len, cobs_tests[i].data_ptr, cobs_tests[i].data_len);
        TEST_ASSERT_EQUAL(COBS_ENCODE_OUT_BUFFER_OVERFLOW, encode_result.status);
    }
}

void test_cobs_fixed_decode_out_buffer_overflow(void)
{
    uint8_t             decode_out[COBS_DECODE_DST_BUF_LEN_MAX(1000)];
    size_t              decode_out_len;
    cobs_decode_result  decode_result;
    size_t              i;


    for (i = 0; i < dimof(cobs_tests); i++)
    {
        memset(decode_out, 'A', sizeof(decode_out));

        // Output buffer is the size of the maximum decoded length. Decoding should always succeed.
        decode_out_len = COBS_DECODE_DST_BUF_LEN_MAX(cobs_tests[i].encoded_len);
        decode_result = cobs_decode(decode_out, decode_out_len, cobs_tests[i].encoded_ptr, cobs_tests[i].encoded_len);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(cobs_tests[i].data_len, decode_result.out_len, cobs_tests[i].description_ptr);
        if (cobs_tests[i].data_len)
        {
            TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(cobs_tests[i].data_ptr, decode_out, cobs_tests[i].data_len, cobs_tests[i].description_ptr);
        }

        memset(decode_out, 'A', sizeof(decode_out));

        if (cobs_tests[i].data_len)
        {
            // Output buffer is just one smaller than the decoded length. It should always overflow.
            decode_out_len = cobs_tests[i].data_len - 1u;
            decode_result = cobs_decode(decode_out, decode_out_len, cobs_tests[i].encoded_ptr, cobs_tests[i].encoded_len);
            TEST_ASSERT_EQUAL_MESSAGE(COBS_DECODE_OUT_BUFFER_OVERFLOW, decode_result.status, cobs_tests[i].description_ptr);
        }
    }
}

void test_cobs_zeros(void)
{
    uint8_t             data[530];
    uint8_t             expected_encode[COBS_ENCODE_DST_BUF_LEN_MAX(530)];
    size_t              expected_encode_len;
    uint8_t             encode_out[COBS_ENCODE_DST_BUF_LEN_MAX(530)];
    uint8_t             decode_out[530];
    cobs_encode_result  encode_result;
    cobs_decode_result  decode_result;
    size_t              i;

    memset(data, 0u, sizeof(data));
    memset(expected_encode, 0x01u, sizeof(expected_encode));

    for (i = 1u; i < dimof(data); i++)
    {
        expected_encode_len = i + 1u;
        encode_result = cobs_encode(encode_out, sizeof(encode_out), data, i);
        TEST_ASSERT_EQUAL_size_t(expected_encode_len, encode_result.out_len);
        TEST_ASSERT_EQUAL_UINT8_ARRAY(expected_encode, encode_out, encode_result.out_len);

        decode_result = cobs_decode(decode_out, sizeof(decode_out), encode_out, encode_result.out_len);
        TEST_ASSERT_EQUAL_size_t(i, decode_result.out_len);
        TEST_ASSERT_EQUAL_UINT8_ARRAY(data, decode_out, i);
    }
}

void test_cobs_255(void)
{
    uint8_t *           p_dst;
    uint8_t             data[530];
    uint8_t             expected_encode[COBS_ENCODE_DST_BUF_LEN_MAX(530)];
    size_t              expected_encode_len;
    uint8_t             encode_out[COBS_ENCODE_DST_BUF_LEN_MAX(530)];
    uint8_t             decode_out[530];
    char                msg[100];
    cobs_encode_result  encode_result;
    cobs_decode_result  decode_result;
    size_t              i;
    size_t              chunk_len;
    size_t              j;

    memset(data, 0xFFu, sizeof(data));
    for (i = 1u; i < dimof(data); i++)
    {
        snprintf(msg, sizeof(msg), "i = %zu", i);
        p_dst = expected_encode;
        expected_encode_len = 0;
        for (j = 0, chunk_len = 0;
            j < i;
            j += chunk_len)
        {
            chunk_len = MIN(254, i - j);
            *p_dst++ = (uint8_t)(chunk_len + 1u);
            memset(p_dst, 0xFFu, chunk_len);
            p_dst += chunk_len;
            expected_encode_len += chunk_len + 1u;
        }

        encode_result = cobs_encode(encode_out, sizeof(encode_out), data, i);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(expected_encode_len, encode_result.out_len, msg);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(expected_encode, encode_out, encode_result.out_len, msg);

        decode_result = cobs_decode(decode_out, sizeof(decode_out), encode_out, encode_result.out_len);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(i, decode_result.out_len, msg);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(data, decode_out, i, msg);
    }
}

void test_cobs_nonzeros(void)
{
    uint8_t *           p_dst;
    uint8_t             data[530];
    uint8_t             expected_encode[COBS_ENCODE_DST_BUF_LEN_MAX(530)];
    size_t              expected_encode_len;
    uint8_t             encode_out[COBS_ENCODE_DST_BUF_LEN_MAX(530)];
    uint8_t             decode_out[530];
    char                msg[100];
    cobs_encode_result  encode_result;
    cobs_decode_result  decode_result;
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

        encode_result = cobs_encode(encode_out, sizeof(encode_out), data, i);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(expected_encode_len, encode_result.out_len, msg);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(expected_encode, encode_out, encode_result.out_len, msg);

        decode_result = cobs_decode(decode_out, sizeof(decode_out), encode_out, encode_result.out_len);
        TEST_ASSERT_EQUAL_size_t_MESSAGE(i, decode_result.out_len, msg);
        TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(data, decode_out, i, msg);
    }
}

void test_cobs_in_place(void)
{
    uint8_t             data[510];
    uint8_t             buffer[COBS_ENCODE_DST_BUF_LEN_MAX(510)];
    uint8_t             expected[COBS_ENCODE_DST_BUF_LEN_MAX(510)];
    cobs_encode_result  encode_result;
    cobs_encode_result  expected_result;
    cobs_decode_result  decode_result;
    size_t              i;
    size_t              j;
    size_t              src_offset;

    for (j = 0u; j < sizeof(data); j++)
    {
        data[j] = ((j % 29u) == 0u) ? 0u : (uint8_t)((j % 251u) + 1u);
    }

    for (i = 0u; i <= sizeof(data); i++)
    {
        src_offset = COBS_ENCODE_SRC_OFFSET(i);
        memcpy(buffer + src_offset, data, i);

        expected_result = cobs_encode(expected, sizeof(expected), data, i);
        encode_result = cobs_encode(buffer, sizeof(buffer), buffer + src_offset, i);

        TEST_ASSERT_EQUAL(COBS_ENCODE_OK, encode_result.status);
        TEST_ASSERT_EQUAL_size_t(expected_result.out_len, encode_result.out_len);
        TEST_ASSERT_EQUAL_UINT8_ARRAY(expected, buffer, encode_result.out_len);

        decode_result = cobs_decode(buffer, sizeof(buffer), buffer, encode_result.out_len);

        TEST_ASSERT_EQUAL(COBS_DECODE_OK, decode_result.status);
        TEST_ASSERT_EQUAL_size_t(i, decode_result.out_len);
        if (i != 0u)
        {
            TEST_ASSERT_EQUAL_UINT8_ARRAY(data, buffer, i);
        }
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

static void test_cobs_null_pointers(void)
{
    uint8_t buffer[4] = { 1u, 0u, 0u, 0u };
    size_t len;
    cobs_encode_result encoded;
    cobs_decode_result decoded;

    for (len = 0u; len <= 1u; len++)
    {
        encoded = cobs_encode(buffer, sizeof(buffer), NULL, len);
        TEST_ASSERT_EQUAL(COBS_ENCODE_NULL_POINTER, encoded.status);
        TEST_ASSERT_EQUAL_size_t(0u, encoded.out_len);
        encoded = cobs_encode(NULL, len, buffer, 1u);
        TEST_ASSERT_EQUAL(COBS_ENCODE_NULL_POINTER, encoded.status);
        TEST_ASSERT_EQUAL_size_t(0u, encoded.out_len);
        decoded = cobs_decode(buffer, sizeof(buffer), NULL, len);
        TEST_ASSERT_EQUAL(COBS_DECODE_NULL_POINTER, decoded.status);
        TEST_ASSERT_EQUAL_size_t(0u, decoded.out_len);
        decoded = cobs_decode(NULL, len, buffer, 1u);
        TEST_ASSERT_EQUAL(COBS_DECODE_NULL_POINTER, decoded.status);
        TEST_ASSERT_EQUAL_size_t(0u, decoded.out_len);
    }
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    UNITY_BEGIN();

    RUN_TEST(test_cobs_null_pointers);

    RUN_TEST(test_COBS_ENCODE_DST_BUF_LEN_MAX);
    RUN_TEST(test_cobs_fixed);
    RUN_TEST(test_cobs_fixed_encode_out_buffer_overflow);
    RUN_TEST(test_cobs_fixed_decode_out_buffer_overflow);
    RUN_TEST(test_cobs_zeros);
    RUN_TEST(test_cobs_255);
    RUN_TEST(test_cobs_nonzeros);
    RUN_TEST(test_cobs_in_place);

    return UNITY_END();

    return 0;
}
